#ifndef NANAMI_GAME_BUILD
#include "DistDiffLiveStep.h"

#include <format>
#include <optional>
#include <string>
#include <vector>

#include "Rclone.h"
#include "Packages/AssetUpdater/Dist/DistStepContext.h"
#include "Packages/AssetUpdater/Text/ByteSize.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    DistStepResult RunDiffLiveStep(const DistRequest& request, IDistStepContext& context)
    {
        const std::optional<AssetManifest> local = LoadManifestForRemote(context, request);
        if (!local)
            return DistStepResult::Failed;

        const DistConfig& config = request.config;
        Rclone rclone(config.rclone, config.remote, [&context](const std::string& line) { context.Print(line); });
        const DistActiveRcloneScope activeRclone(context, rclone);
        if (context.IsCanceled())
            return DistStepResult::Canceled;

        std::optional<AssetManifest> live;
        try
        {
            live = rclone.ReadLiveManifest();
        }
        catch (const DistUploadError& error)
        {
            context.Print(std::string("ERROR: ") + error.what());
            return DistStepResult::Failed;
        }
        if (!live)
        {
            context.Print("公開中の manifest.json はまだありません (初回リリースは全件が新規)");
            live = AssetManifest{};
            live->version = "(none)";
        }

        const ManifestDiff diff = ManifestDiff::Between(*live, *local);
        context.Print(std::format("{} -> {}", live->version, local->version));
        if (diff.IsUpToDate())
        {
            context.Print("  更新なし");
            return DistStepResult::Succeeded;
        }
        context.Print(std::format("  新規 {} / 変更 {} / 削除 {} / ダウンロード {}", diff.added.size(), diff.changed.size(), diff.removedPaths.size(), FormatBytes(diff.downloadBytes)));

        std::vector<std::string> changes;
        for (const ManifestEntry& entry : diff.added)
            changes.push_back(std::format("+ {} ({})", entry.path, FormatBytes(entry.TotalSize())));
        for (const ManifestEntry& entry : diff.changed)
            changes.push_back(std::format("~ {} ({})", entry.path, FormatBytes(entry.TotalSize())));
        for (const std::string& path : diff.removedPaths)
            changes.push_back("- " + path);
        context.PrintSamples(changes);
        return DistStepResult::Succeeded;
    }
}
#endif
