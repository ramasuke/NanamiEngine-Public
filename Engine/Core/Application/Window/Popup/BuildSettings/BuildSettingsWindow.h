#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include "Engine/Core/Application/Window/Popup/Interface/IPopupWindow.h"
#include "Engine/Core/Application/Window/Popup/Factory/PopupWindowFactory.h"

namespace NanamiEngine::Core::PopupWindow
{
    // NOTE: 製品名・起動シーン・構成・出力先といった Game 版のビルド設定の編集とビルドの実行
    class NANAMI_API BuildSettingsWindow final : public IPopupWindow
    {
    public:
        BuildSettingsWindow();
        ::Guid& Guid() override { return guid_; }
        PopupWindowState OnDraw(PopupWindowDrawGuiContext context) override;
        // NOTE: 次に描くときに前面へ出す
        void RequestFocus() { focusRequested_ = true; }

    private:
        // NOTE: 編集中は入力途中の文字列を保ち、それ以外は保存済みの値を映す入力欄
        struct NANAMI_API TextField
        {
            char buffer[512] = {};
            bool active      = false;
        };

        void OnDrawGameSettings();
        void OnDrawBuildSettings();
        void OnDrawActions();
        void OnDrawLastBuild();

        // NOTE: ImGui のウィンドウ ID を重複させないための通し番号
        static int counter_;
        int       id_;
        ::Guid    guid_;
        bool      focusRequested_ = true;
        TextField productName_;
        TextField clientVersion_;
        TextField outputDirectory_;
        TextField msBuildPath_;
    };

    REGISTER_POPUP_WINDOW(BuildSettingsWindow, "Build");
}
