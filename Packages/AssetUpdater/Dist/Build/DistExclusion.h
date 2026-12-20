#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

namespace NanamiEngine::AssetUpdater::Dist
{
    [[nodiscard]] NANAMI_API bool IsExcludedFromDistribution(const std::string& relPosix);
}
