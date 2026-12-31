#include "RunningEnemyBehaviourTreeWindow.h"

#include <imgui.h>

int Editor::Npc::Enemy::RunningEnemyBehaviourTreeWindow::counter_ = 0;

namespace Editor::Npc::Enemy
{
    RunningEnemyBehaviourTreeWindow::RunningEnemyBehaviourTreeWindow()
    {
        id_ = counter_++;
    }

    NanamiEngine::Core::PopupWindow::PopupWindowState RunningEnemyBehaviourTreeWindow::OnDraw(NanamiEngine::Core::PopupWindow::PopupWindowDrawGuiContext context)
    {
        bool isOpen = true;
        ImGui::Begin(("Running BehaviourTree Viewer (Enemy)##" + std::to_string(id_)).c_str(), &isOpen);
        ImGui::Checkbox("isLock", &isLockedContent_);

        const auto tree = targetTree_.lock();
        if (!tree)
        {
            ImGui::TextDisabled("NPCを選択し、\"実行中のBehaviourTreeを表示\"を押してください");
        }

        ImGui::End();

        if (tree)
        {
            tree->OnDrawGraphEditorGui(true);
            tree->OnDrawGui();
        }

        return isOpen ? NanamiEngine::Core::PopupWindow::PopupWindowState::Open : NanamiEngine::Core::PopupWindow::PopupWindowState::Closed;
    }

    void RunningEnemyBehaviourTreeWindow::TryAddTarget(const std::weak_ptr<GameCore::Npc::Enemy::BehaviourTree>& tree)
    {
        if (!isLockedContent_)
            targetTree_ = tree;
    }
}
