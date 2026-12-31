#ifndef NANAMI_GAME_BUILD
#include "DistBuildStep.h"

#include <filesystem>
#include <format>
#include <string>
#include <string_view>
#include <vector>

#include "DistManifestBuilder.h"
#include "DistScan.h"
#include "Packages/AssetUpdater/Dist/DistStepContext.h"
#include "Packages/AssetUpdater/Text/ByteSize.h"
#include "Packages/AssetUpdater/Text/Utf8.h"
#include "Packages/AssetUpdater/Text/VersionString.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    namespace
    {
        constexpr wchar_t DIST_BUILD_STEP_ASSETS_ROOT[] = L"Assets";

        bool CheckBuildVersion(IDistStepContext& context, const std::string_view name, const std::string& version)
        {
            if (IsValidVersionString(version))
                return true;
            
            context.Print(std::format("ERROR: {} '{}' は版として使えません", name, version));
            return false;
        }

        void PrintBuildSummary(IDistStepContext& context, const DistRequest& request, const DistScanResult& result, const std::string& baseUrl)
        {
            context.Print("scanned  Assets");
            context.Print(std::format("  assets      {:>5}  (.meta あり)", result.AssetCount()));
            context.Print(std::format("  companions  {:>5}  (.meta 無し / 相対参照される随伴ファイル)", result.CompanionCount()));
            context.Print(std::format("  .meta       {:>5}  (本体エントリに畳んだ)", result.foldedMeta.size()));
            context.Print(std::format("  excluded    {:>5}  (開発専用)", result.excluded.size()));
            context.Print("");
            context.Print(std::format("manifest {} -> {}", request.version, WideToUtf8(request.ManifestPath().wstring())));
            context.Print(std::format("  requiredClientVersion {}", request.requiredClientVersion));
            context.Print(std::format("  entries     {:>5}", result.entries.size()));
            context.Print(std::format("  total       {:>9}", FormatBytes(result.TotalBytes())));
            context.Print(std::format("  baseUrl     {}", baseUrl.empty() ? std::string("(未設定: upload できません)") : baseUrl));
        }

        void PrintBuildWarnings(IDistStepContext& context, const DistScanResult& result)
        {
            const auto printGroup = [&context](const std::string& heading, const std::vector<std::string>& paths)
            {
                if (paths.empty())
                    return;
                context.Print("");
                context.Print(heading);
                context.PrintSamples(paths);
            };
            printGroup(std::format("WARNING: .meta はあるが guid を読めなかったファイルが {} 件あります", result.missingGuid.size()), result.missingGuid);
            // NOTE: ダウンロード URL は baseUrl + <hash> なので影響しない
            printGroup(std::format("NOTE: 非ASCII のパスが {} 件あります (クライアントはローカルへ書くとき UTF-8 → UTF-16 変換が必要)", result.nonAscii.size()), result.nonAscii);
            printGroup(std::format("NOTE: CP932 のまま残っている .meta が {} 件あります", result.shiftJisMeta.size()), result.shiftJisMeta);
        }

        // NOTE: キー名がクライアントの TryParse とずれると、クライアントは例外を出さず差分 0 件になる
        std::string VerifyWrittenManifest(const AssetManifest& written, const std::filesystem::path& path)
        {
            AssetManifest loaded;
            std::string   error;
            if (!AssetManifest::TryLoadFile(path, loaded, error))
                return "クライアントの読み手で読めません: " + error;

            const auto changed = [](const std::string_view field) { return std::format("読み戻すと {} が変わります", field); };
            if (loaded.version != written.version)
                return changed("version");
            if (loaded.requiredClientVersion != written.requiredClientVersion)
                return changed("requiredClientVersion");
            if (loaded.baseUrl != written.baseUrl)
                return changed("baseUrl");
            if (loaded.entries.size() != written.entries.size())
                return std::format("読み戻すとエントリ数が変わります: {} -> {}", written.entries.size(), loaded.entries.size());
            for (std::size_t i = 0; i < written.entries.size(); ++i)
            {
                const ManifestEntry& before = written.entries[i];
                const ManifestEntry& after  = loaded.entries[i];
                if (before.guid != after.guid || before.path != after.path || before.hash != after.hash
                    || before.metaHash != after.metaHash || before.size != after.size || before.metaSize != after.metaSize)
                    return changed("エントリ " + before.path);
            }
            return {};
        }
    }

    DistStepResult RunBuildStep(const DistRequest& request, IDistStepContext& context)
    {
        if (!CheckBuildVersion(context, "version", request.version) || !CheckBuildVersion(context, "requiredClientVersion", request.requiredClientVersion))
            return DistStepResult::Failed;

        const std::filesystem::path& repoRoot   = request.repoRoot;
        const std::filesystem::path  assetsRoot = repoRoot / DIST_BUILD_STEP_ASSETS_ROOT;
        const auto isCanceled = [&context] { return context.IsCanceled(); };

        context.Print("Assets/ を走査しています...");
        const DistScanResult result = ScanAssets(assetsRoot, repoRoot, isCanceled);
        if (result.canceled || context.IsCanceled())
            return DistStepResult::Canceled;
        if (!result.error.empty())
        {
            context.Print("ERROR: " + result.error);
            return DistStepResult::Failed;
        }

        const std::string   baseUrl  = request.config.FilesBaseUrl();
        const AssetManifest manifest = BuildManifest(result, request.version, request.requiredClientVersion, baseUrl);
        if (const std::string error = WriteManifestFile(manifest, request.ManifestPath()); !error.empty())
        {
            context.Print("ERROR: " + error);
            return DistStepResult::Failed;
        }
        if (const std::string error = VerifyWrittenManifest(manifest, request.ManifestPath()); !error.empty())
        {
            std::error_code removeError;
            std::filesystem::remove(request.ManifestPath(), removeError);
            context.Print("ERROR: " + error + "。manifest は消しました");
            return DistStepResult::Failed;
        }

        PrintBuildSummary(context, request, result, baseUrl);
        PrintBuildWarnings(context, result);
        return DistStepResult::Succeeded;
    }
}
#endif
