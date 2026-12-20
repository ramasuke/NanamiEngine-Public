#ifndef NANAMI_GAME_BUILD
#include "DistStepContext.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    void IDistStepContext::PrintSamples(const std::vector<std::string>& lines)
    {
        for (size_t i = 0; i < lines.size() && i < DIST_STEP_SAMPLE_LIMIT; ++i)
            Print("  " + lines[i]);
    }

    DistActiveRcloneScope::DistActiveRcloneScope(IDistStepContext& context, Rclone& rclone) : context_(context)
    {
        context_.SetActiveRclone(&rclone);
    }

    DistActiveRcloneScope::~DistActiveRcloneScope()
    {
        context_.SetActiveRclone(nullptr);
    }

    std::optional<AssetManifest> LoadManifestForRemote(IDistStepContext& context, const DistRequest& request)
    {
        if (request.config.remote.empty())
        {
            context.Print("ERROR: 配信先 (Remote) がありません。Asset Dist の設定で指定してください");
            return std::nullopt;
        }

        AssetManifest manifest;
        if (std::string error; !AssetManifest::TryLoadFile(request.ManifestPath(), manifest, error))
        {
            context.Print("ERROR: manifest.json を読めませんでした (先に Build Manifest): " + error);
            return std::nullopt;
        }
        return manifest;
    }
}
#endif
