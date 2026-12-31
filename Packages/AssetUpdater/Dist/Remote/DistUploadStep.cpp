#ifndef NANAMI_GAME_BUILD
#include "DistUploadStep.h"

#include <cstdint>
#include <filesystem>
#include <format>
#include <map>
#include <optional>
#include <string>
#include <system_error>
#include <unordered_set>
#include <vector>

#include <windows.h>

#include "DistUpload.h"
#include "Rclone.h"
#include "Packages/AssetUpdater/Dist/DistStepContext.h"
#include "Packages/AssetUpdater/Text/ByteSize.h"
#include "Packages/AssetUpdater/Text/Utf8.h"
#include "Packages/AssetUpdater/Text/VersionString.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    namespace
    {
        // NOTE: 一時フォルダ。抜けるときに中身ごと消す
        class DistUploadStagingDirectory final
        {
        public:
            DistUploadStagingDirectory()
            {
                std::error_code error;
                const std::filesystem::path base = std::filesystem::temp_directory_path(error);
                if (error)
                    return;
                for (int attempt = 0; attempt < 16; ++attempt)
                {
                    const std::filesystem::path candidate = base / std::format(L"nanami-dist-{}-{}-{}", GetCurrentProcessId(), GetTickCount64(), attempt);
                    if (std::filesystem::create_directory(candidate, error) && !error)
                    {
                        path_ = candidate;
                        return;
                    }
                }
            }
            ~DistUploadStagingDirectory()
            {
                if (path_.empty())
                    return;

                std::error_code error;
                std::filesystem::remove_all(path_, error);
            }
            DistUploadStagingDirectory(const DistUploadStagingDirectory&)            = delete;
            DistUploadStagingDirectory& operator=(const DistUploadStagingDirectory&) = delete;

            [[nodiscard]] const std::filesystem::path& Path() const { return path_; }

        private:
            std::filesystem::path path_;
        };

        struct DistUploadPlan
        {
            std::filesystem::path           manifestPath;
            std::string                     version;
            std::string                     versionedName;
            std::map<std::string, DistBlob> blobs;
            // NOTE: remote にまだ無いもの
            std::vector<DistBlob>           todo;
        };

        bool CheckUploadManifest(IDistStepContext& context, const DistConfig& config, const AssetManifest& manifest)
        {
            if (!IsValidVersionString(manifest.version))
            {
                context.Print(std::format("ERROR: version '{}' はファイル名に使えません", manifest.version));
                return false;
            }
            if (!manifest.baseUrl.ends_with("/files/"))
            {
                context.Print(std::format("ERROR: baseUrl が files/ を指していません: '{}'", manifest.baseUrl));
                context.Print("       クライアントは baseUrl + <hash> で取りに来るので、build し直してください");
                return false;
            }
            if (!config.FilesBaseUrl().empty() && manifest.baseUrl != config.FilesBaseUrl())
                context.Print(std::format("WARNING: baseUrl ({}) が設定の公開 URL ({}) と違います", manifest.baseUrl, config.FilesBaseUrl()));
            return true;
        }

        bool CheckLockedFiles(IDistStepContext& context, const AssetManifest& live, const AssetManifest& next)
        {
            const std::vector<std::string> locked = LockedFileChanges(live, next);
            if (locked.empty() || IsOlderVersion(live.requiredClientVersion, next.requiredClientVersion))
                return true;

            context.Print(std::format("ERROR: 公開中の {} から、ゲームの実行中は差し替えられないファイルが変わります。", live.version));
            context.Print("       フォントは起動時に Windows へ登録されて終了まで外れないので、タイトル画面の更新では置き換えられず、");
            context.Print("       全員の適用が失敗し続けます。新しい zip を配ったうえで、Required Client Version を");
            context.Print(std::format("       公開中の '{}' より上げて build し直してください", live.requiredClientVersion));
            context.PrintSamples(locked);
            return false;
        }

        void PrintUploadPlan(IDistStepContext& context, const DistUploadPlan& plan, const std::string& remote)
        {
            std::uint64_t todoBytes = 0;
            for (const DistBlob& blob : plan.todo)
                todoBytes += blob.size;
            context.Print(std::format("manifest {}  ({})", plan.version, WideToUtf8(plan.manifestPath.wstring())));
            context.Print(std::format("remote   {}", remote));
            context.Print(std::format("  blobs referenced   {:>5}", plan.blobs.size()));
            context.Print(std::format("  already on remote  {:>5}", plan.blobs.size() - plan.todo.size()));
            context.Print(std::format("  to upload          {:>5}  ({})", plan.todo.size(), FormatBytes(todoBytes)));
        }

        void PrintUploadProblems(IDistStepContext& context, const std::vector<std::string>& problems)
        {
            if (problems.empty())
                return;
            context.Print("");
            context.Print(std::format("ERROR: 検証に失敗したファイルが {} 件あります", problems.size()));
            context.PrintSamples(problems);
        }

        DistStepResult VerifyMissingBlobs(IDistStepContext& context, const DistUploadPlan& plan)
        {
            const std::vector<std::string> problems = StageBlobs(plan.todo, {}, [&context] { return context.IsCanceled(); });
            if (context.IsCanceled())
                return DistStepResult::Canceled;
            PrintUploadProblems(context, problems);
            context.Print("");
            context.Print("(dry-run: 何も上げていません)");
            return problems.empty() ? DistStepResult::Succeeded : DistStepResult::Failed;
        }

        // NOTE: 一時フォルダへ写しながら検証し、1 つでも食い違えば何も上げない
        bool UploadMissingBlobs(IDistStepContext& context, Rclone& rclone, const DistUploadPlan& plan)
        {
            const DistUploadStagingDirectory staging;
            if (staging.Path().empty())
            {
                context.Print("ERROR: 一時フォルダを作れませんでした");
                return false;
            }
            const std::vector<std::string> problems = StageBlobs(plan.todo, staging.Path(), [&context] { return context.IsCanceled(); });
            if (context.IsCanceled())
                return false;
            if (!problems.empty())
            {
                PrintUploadProblems(context, problems);
                context.Print("");
                context.Print("中止しました (何も上げていません)");
                return false;
            }
            if (!plan.todo.empty())
            {
                context.Print("");
                rclone.UploadBlobs(staging.Path());
            }
            return true;
        }

        // NOTE: マニフェストが参照するものが全部そろってからでないと、manifest.json は置かない
        bool ReleaseManifest(IDistStepContext& context, Rclone& rclone, const DistUploadPlan& plan)
        {
            const std::unordered_set<std::string> uploaded = rclone.ListBlobHashes();
            size_t missing = 0;
            for (const auto& [digest, blob] : plan.blobs)
            {
                if (!uploaded.contains(digest))
                    ++missing;
            }
            if (missing > 0)
            {
                context.Print("");
                context.Print(std::format("ERROR: 上げたあとも remote に無いブロブが {} 件あります。manifest は置いていません", missing));
                return false;
            }

            context.Print("");
            if (rclone.UploadFileOnce(plan.manifestPath, plan.versionedName, DIST_BLOB_CACHE_CONTROL))
                context.Print("  uploaded  " + plan.versionedName);
            else
                context.Print("  unchanged " + plan.versionedName + " (同じ内容がすでにある)");

            rclone.UploadFile(plan.manifestPath, "manifest.json", DIST_MANIFEST_CACHE_CONTROL);
            context.Print("  released  manifest.json -> " + plan.version);
            return true;
        }
    }

    DistStepResult RunUploadStep(const DistRequest& request, const bool dryRun, IDistStepContext& context)
    {
        const std::optional<AssetManifest> manifest = LoadManifestForRemote(context, request);
        if (!manifest)
            return DistStepResult::Failed;

        const DistConfig& config = request.config;
        if (!CheckUploadManifest(context, config, *manifest))
            return DistStepResult::Failed;

        Rclone rclone(config.rclone, config.remote, [&context](const std::string& line) { context.Print(line); });
        const DistActiveRcloneScope activeRclone(context, rclone);
        if (context.IsCanceled())
            return DistStepResult::Canceled;

        DistUploadPlan plan;
        plan.manifestPath  = request.ManifestPath();
        plan.version       = manifest->version;
        plan.versionedName = "manifest-" + plan.version + ".json";
        plan.blobs         = BlobsOf(*manifest, request.repoRoot);

        std::optional<AssetManifest>    live;
        std::unordered_set<std::string> existing;
        try
        {
            if (rclone.VersionedConflicts(plan.manifestPath, plan.versionedName))
            {
                context.Print(std::format("ERROR: {} はすでに別の内容で存在します。Version を上げて build し直してください", plan.versionedName));
                return DistStepResult::Failed;
            }
            live     = rclone.ReadLiveManifest();
            existing = rclone.ListBlobHashes();
        }
        catch (const DistUploadError& error)
        {
            context.Print(std::string("ERROR: ") + error.what());
            return DistStepResult::Failed;
        }
        if (live && !CheckLockedFiles(context, *live, *manifest))
            return DistStepResult::Failed;

        plan.todo = PlanUpload(plan.blobs, existing);
        PrintUploadPlan(context, plan, config.remote);
        if (dryRun)
            return VerifyMissingBlobs(context, plan);

        try
        {
            if (!UploadMissingBlobs(context, rclone, plan) || !ReleaseManifest(context, rclone, plan))
                return DistStepResult::Failed;
        }
        catch (const DistUploadError& error)
        {
            context.Print("");
            context.Print(std::string("ERROR: ") + error.what());
            return DistStepResult::Failed;
        }

        if (const std::string manifestUrl = config.ManifestUrl(); !manifestUrl.empty())
        {
            context.Print("");
            context.Print("  " + manifestUrl);
        }
        return DistStepResult::Succeeded;
    }
}
#endif
