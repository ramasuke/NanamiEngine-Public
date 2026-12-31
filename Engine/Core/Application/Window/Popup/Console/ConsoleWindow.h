#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Application/Window/Popup/Interface/IPopupWindow.h"
#include "Engine/Core/Application/Window/Popup/Factory/PopupWindowFactory.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"

namespace NanamiEngine::Core::PopupWindow
{
    class NANAMI_API ConsoleWindow final : public IPopupWindow
    {
    public:
        ConsoleWindow();
        ::Guid& Guid() override { return guid_; }
        PopupWindowState OnDraw(PopupWindowDrawGuiContext context) override;

    private:
        // NOTE: ImGui のウィンドウ ID を重複させないための通し番号
        static int counter_;
        int id_;
        ::Guid guid_;
        char searchBuffer_[128] = {};
        bool showInfo_    = true;
        bool showWarning_ = true;
        bool showError_   = true;
        bool collapse_    = false;
        bool autoScroll_  = true;
    };

    REGISTER_POPUP_WINDOW(ConsoleWindow, "General");
}
