#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Popup/Interface/IPopupWindow.h"
#include "Engine/Core/Application/Window/Popup/Factory/PopupWindowFactory.h"
#include "Engine/Module/Network/Engine_Network_PacketLog.h"

namespace NanamiEngine::Core::PopupWindow
{
    class NANAMI_API NetworkLoggerWindow final : public IPopupWindow
    {
    public:
        NetworkLoggerWindow();
        ::Guid& Guid() override { return guid_; }
        PopupWindowState OnDraw(PopupWindowDrawGuiContext context) override;

    private:
        // NOTE: ImGui のウィンドウ ID を重複させないための通し番号
        static int counter_;
        int id_;
        ::Guid guid_;
        char searchBuffer_[128] = {};
        bool showSend_    = true;
        bool showReceive_ = true;
        bool autoScroll_  = true;
    };

    REGISTER_POPUP_WINDOW(NetworkLoggerWindow, "Debug::Network");
}
