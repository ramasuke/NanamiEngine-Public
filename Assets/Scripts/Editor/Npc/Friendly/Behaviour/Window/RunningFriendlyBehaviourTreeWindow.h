#pragma once
#include <memory>

#include <Engine/Core/Application/Window/Popup/Interface/IPopupWindow.h>
#include <Engine/Core/Application/Window/Popup/Factory/PopupWindowFactory.h>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Friendly_BehaviourTree.h"

namespace Editor::Npc::Friendly
{
    // NOTE: 実行中の FriendlyNpc の BehaviourTree をリアルタイムに覗く PopupWindow
    class RunningFriendlyBehaviourTreeWindow final : public NanamiEngine::Core::PopupWindow::IPopupWindow
    {
    public:
        RunningFriendlyBehaviourTreeWindow();
        ::Guid& Guid() override { return guid_; }
        NanamiEngine::Core::PopupWindow::PopupWindowState OnDraw(NanamiEngine::Core::PopupWindow::PopupWindowDrawGuiContext context) override;
        void TryAddTarget(const std::weak_ptr<GameCore::Npc::Friendly::BehaviourTree>& tree);

    private:
        static int counter_;
        int id_;
        ::Guid guid_;
        std::weak_ptr<GameCore::Npc::Friendly::BehaviourTree> targetTree_;
        bool isLockedContent_ = false;
    };

    REGISTER_POPUP_WINDOW(RunningFriendlyBehaviourTreeWindow, "Debug::Behaviour Tree");
}
