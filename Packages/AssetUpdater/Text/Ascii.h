#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

namespace NanamiEngine::AssetUpdater
{
    // NOTE: ASCII の大文字だけを小文字にする
    [[nodiscard]] NANAMI_API std::string AsciiLower(std::string text);
}
