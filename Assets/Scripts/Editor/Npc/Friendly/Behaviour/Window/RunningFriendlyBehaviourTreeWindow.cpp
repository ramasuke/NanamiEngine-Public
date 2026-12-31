#include "RunningFriendlyBehaviourTreeWindow.h"

#include <imgui.h>

int Editor::Npc::Friendly::RunningFriendlyBehaviourTreeWindow::counter_ = 0;

namespace Editor::Npc::Friendly
{
    RunningFriendlyBehaviourTreeWindow::RunningFriendlyBehaviourTreeWindow()
    {
        id_ = counter_++;
    }

    NanamiEngine::Core::PopupWindow::PopupWindowState RunningFriendlyBehaviourTreeWindow::OnDraw(NanamiEngine::Core::PopupWindow::PopupWindowDrawGuiContext context)
    {
        bool isOpen = true;
        ImGui::Begin(("Running BehaviourTree Viewer (Friendly)##" + std::to_string(id_)).c_str(), &isOpen);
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

    void RunningFriendlyBehaviourTreeWindow::TryAddTarget(const std::weak_ptr<GameCore::Npc::Friendly::BehaviourTree>& tree)
    {
        if (!isLockedContent_)
            targetTree_ = tree;
    }
}
