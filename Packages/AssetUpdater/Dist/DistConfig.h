#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

namespace NanamiEngine::AssetUpdater::Dist
{
    struct NANAMI_API DistConfig
    {
        // NOTE: r2:nanami-assets のような、rclone の remote とバケット
        std::string remote;
        
        // NOTE: プレイヤーが読むアセットの公開URL
        std::string publicBaseUrl;
        std::string rclone = "rclone";
        
        [[nodiscard]] std::string FilesBaseUrl() const;
        [[nodiscard]] std::string ManifestUrl () const;
    };
}
