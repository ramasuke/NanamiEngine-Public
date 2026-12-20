#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>
#include <filesystem>
#include <string>

#include "DistConfig.h"

namespace NanamiEngine::AssetUpdater::Dist
{
    enum class DistStep
    {
        None,
        // NOTE: Assets/ を走査して manifest.json を書き出す
        Build,
        // NOTE: 何を上げるかの表示と中身の検証だけ行う
        DryRun,
        // NOTE: 参照ファイルを配信先へ上げ、最後に manifest.json を差し替える
        Release,
        // NOTE: 公開中の manifest.json と手元の manifest.json の差分を、クライアントが落とす量として出す
        DiffLive,
    };

    enum class DistStepResult : uint8_t
    {
        Succeeded,
        Failed,
        Canceled,
    };

    struct NANAMI_API DistRequest
    {
        DistStep              step = DistStep::None;
        std::string           version;
        // NOTE: これ未満のクライアントには更新を当てない
        std::string           requiredClientVersion;
        DistConfig            config;
        // NOTE: Assets/ と manifest.json のあるプロジェクトのルート
        std::filesystem::path repoRoot;

        // NOTE: Build が書き出し、ほかのステップが読む手元の manifest.json
        [[nodiscard]] std::filesystem::path ManifestPath() const { return repoRoot / L"manifest.json"; }
    };
}
