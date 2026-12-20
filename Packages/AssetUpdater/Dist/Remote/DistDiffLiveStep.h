#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>

namespace NanamiEngine::AssetUpdater::Dist
{
    struct DistRequest;
    class IDistStepContext;
    enum class DistStepResult : uint8_t;

    [[nodiscard]] NANAMI_API DistStepResult RunDiffLiveStep(const DistRequest& request, IDistStepContext& context);
}
