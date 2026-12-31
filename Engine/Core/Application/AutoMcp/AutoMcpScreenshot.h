#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include "AutoMcpJson.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Core::Application::AutoMcp
{
    struct NANAMI_API AutoMcpCapture
    {
        Platform::GraphHandle sourceHandle = Platform::GraphHandle::Invalid();
        int width        = 0;
        int height       = 0;
    };

    class AutoMcpServer;

    class NANAMI_API AutoMcpScreenshot final
    {
        friend class AutoMcpServer;

        AutoMcpScreenshot() = delete;

        // NOTE: 現在の描画先をコピーする。描画先は切り替えないので ImGui 描画前でも呼べる
        [[nodiscard]] static AutoMcpCapture Grab();
        // NOTE: 縮小して保存し、保存先を result に書く。描画先を一時的に切り替えるので ImGui 描画後に呼ぶ
        static void Save(const AutoMcpCapture& capture, const std::string& format, int maxWidth, int quality, JsonValue& result, JsonAllocator& allocator);
        static void Release(AutoMcpCapture& capture);
    };
}
