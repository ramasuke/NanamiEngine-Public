#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>
#include <string>

namespace NanamiEngine::AssetUpdater
{
    [[nodiscard]] NANAMI_API std::string FormatBytes(std::uint64_t count);
}
