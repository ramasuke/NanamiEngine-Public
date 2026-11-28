#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

namespace NanamiEngine::Core::Application::Display
{
    // NOTE: メインウィンドウの表示方法。AppConfiguration の WindowWidth/Height で決まる描画解像度はどのモードでも変わらない
    enum class WindowDisplayMode
    {
        Windowed,
        Borderless,
        Fullscreen,
    };

    [[nodiscard]] NANAMI_API const char*       ToString(WindowDisplayMode mode);
    [[nodiscard]] NANAMI_API WindowDisplayMode WindowDisplayModeFromString(const std::string& text, WindowDisplayMode fallback);
}
