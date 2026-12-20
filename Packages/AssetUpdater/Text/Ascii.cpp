#include "Ascii.h"

#include <algorithm>

namespace NanamiEngine::AssetUpdater
{
    std::string AsciiLower(std::string text)
    {
        std::ranges::transform(text, text.begin(), [](const char c) { return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c; });
        return text;
    }
}
