#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <memory>

#include "Engine/Core/Application/Window/Main/Interface/IMainWindow.h"
#include "Engine/Core/Application/Editor/Camera/Free/Editor3DCamera.h"
#include "Engine/Module/Asset/MV1/MV1File.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Scene
{
    class SceneGameObject;
}

namespace NanamiEngine::Module::Component
{
    class ModelRenderer;
}

namespace NanamiEngine::Core::Application::AutoMcp
{
    class AutoMcpEngineAccess;
}

namespace NanamiEngine::Core::MainWindow
{
    // NOTE: GameObject + ModelRenderer とカメラ・グリッドで、モデル 1 体を置いて眺めるプレビュー環境
    class NANAMI_API ModelPreviewStage final
    {
        friend class ::NanamiEngine::Core::Application::AutoMcp::AutoMcpEngineAccess;

    public:
        // NOTE: owner をカレント MainWindow にしてから model をプレビュー GameObject の ModelRenderer に設定する
        void SetModel(const std::shared_ptr<IMainWindow>& owner, const std::shared_ptr<Module::Asset::Mv1File>& model);
        // NOTE: プレビュー用 GameObject ごと破棄する。モデルは ModelRenderer::OnDestroy で MV1DeleteModel される
        void ClearModel();
        // NOTE: 非同期ロード中に設定して handle が -1 のままのモデルを、ロード完了後に取り直す
        void PollModelLoad();
        // NOTE: カメラ更新とグリッド描画。LifeCycle の描画より前に呼ぶ
        void UpdateViewport();
        void RequestFrame() { pendingFrame_ = true; }

        void DrawViewportGui();
        void DrawPreviewObjectGui() const;

        // NOTE: 表示中モデルの DxLib ハンドル。未設定・ロード待ちなら -1
        [[nodiscard]] Platform::ModelHandle ModelHandle() const;
        [[nodiscard]] std::shared_ptr<Module::Component::ModelRenderer> Renderer() const { return modelRenderer_.lock(); }
        [[nodiscard]] glm::mat4 PreviewWorldMatrix() const;

    private:
        void EnsurePreviewObject(const std::shared_ptr<IMainWindow>& owner);
        // NOTE: モデルのワールド AABB から、frameViewDirection_ の向きで全体が入る位置にカメラを置く
        void FrameCamera();
        void DrawGrid() const;
        [[nodiscard]] static glm::vec3 DefaultFrameViewDirection();

        Module::Component::Editor3DCamera               camera_;
        glm::vec3                                       frameViewDirection_ = DefaultFrameViewDirection();
        std::shared_ptr<Scene::SceneGameObject>         previewObject_;
        std::weak_ptr<Module::Component::ModelRenderer> modelRenderer_;
        std::shared_ptr<Module::Asset::Mv1File>         model_;
        // NOTE: 非同期ロードの完了を待ち、ハンドル取得後に一度だけ FrameCamera する
        bool  pendingFrame_ = false;
        bool  showGrid_     = true;
        float gridStep_     = 10.0f;
    };
}
