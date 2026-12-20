#include "ByteSize.h"

#include <format>

namespace NanamiEngine::AssetUpdater
{
    std::string FormatBytes(const std::uint64_t count)
    {
        const double value = static_cast<double>(count);
        if (count < 1024)
            return std::format("{} B", count);
        if (count < 1024ull * 1024)
            return std::format("{:.1f} KB", value / 1024);
        if (count < 1024ull * 1024 * 1024)
            return std::format("{:.1f} MB", value / (1024 * 1024));
        return std::format("{:.2f} GB", value / (1024.0 * 1024 * 1024));
    }
}
