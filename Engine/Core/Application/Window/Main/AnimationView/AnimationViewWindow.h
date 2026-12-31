#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <memory>
#include <optional>

#include "Engine/Core/Application/Window/Main/MainWindowBase.h"
#include "Engine/Core/Application/Window/Main/Factory/MainWindowFactory.h"
#include "Engine/Core/Application/Window/Main/Preview/ModelPreviewStage.h"
#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/MV1/MV1File.h"
#include "AnimationPreviewSlot.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Core::Application::AutoMcp
{
    class AutoMcpEngineAccess;
}

namespace NanamiEngine::Core::MainWindow
{
    // NOTE: モデルにアニメーションクリップを当てて再生・シーク・2 クリップのブレンドを確認するビューア
    class NANAMI_API AnimationViewWindow final : public MainWindowBase<Module::Asset::Mv1File>
    {
        friend class ::NanamiEngine::Core::Application::AutoMcp::AutoMcpEngineAccess;

    public:
        AnimationViewWindow();
        void AddContent(const std::shared_ptr<Module::Asset::Mv1File>& content) override;

    private:
        void OnUpdate () override;
        void OnDrawGui(MainWindowDrawGuiContext context) override;
        void OnSave   () override;

        // NOTE: modelFile_ がドラッグ&ドロップ等で差し替わっていたらプレビューに反映する
        void SyncModelField();
        // NOTE: ルートフレームの水平移動を描画オフセットで打ち消し、モデルをその場に留める
        void UpdateRootMotionLock(Platform::ModelHandle modelHandle);
        void DrawTransportGui();
        void DrawRootMotionGui(Platform::ModelHandle modelHandle);

        ModelPreviewStage             stage_;
        FIELD(Module::Asset::Mv1File) modelFile_;
        std::optional<Guid>           appliedModelGuid_;

        AnimationPreviewSlot slotA_;
        AnimationPreviewSlot slotB_;
        bool  isPlaying_   = true;
        bool  useBlend_    = false;
        // NOTE: スロット B のブレンド率。A は 1 - blendWeight_
        float blendWeight_ = 0.5f;
        // NOTE: ゲーム側 AnimationClipNode は NameCheck 無しでアタッチしている
        bool  nameCheck_   = false;

        bool                lockRootMotion_  = false;
        int                 rootFrameIndex_  = -1;
        std::optional<Guid> rootFrameModelGuid_;
    };

    REGISTER_MAIN_WINDOW(AnimationViewWindow, "Viewer")
}
