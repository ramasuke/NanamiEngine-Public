#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <memory>

#include "Engine/Core/Application/Window/Popup/Interface/IPopupWindow.h"
#include "Engine/Core/Application/Window/Popup/Factory/PopupWindowFactory.h"
#include "Engine/Module/AnimationTree/AnimationTree.h"

namespace NanamiEngine::Core::PopupWindow
{
    // NOTE: 実行中の Animator の AnimationTree をリアルタイムに覗く
    class NANAMI_API RunningAnimationTreeWindow final : public IPopupWindow
    {
    public:
        RunningAnimationTreeWindow();
        ::Guid& Guid() override { return guid_; }
        PopupWindowState OnDraw(PopupWindowDrawGuiContext context) override;
        void TryAddTarget(const std::weak_ptr<Module::AnimationTree::AnimationTree>& tree);

    private:
        static int counter_;
        int id_;
        ::Guid guid_;
        std::weak_ptr<Module::AnimationTree::AnimationTree> targetTree_;
        bool isLockedContent_ = false;
    };

    REGISTER_POPUP_WINDOW(RunningAnimationTreeWindow, "Debug::Animation");
}
