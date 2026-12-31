#pragma once
#include <Engine/Core/Application/Window/Main/MainWindowBase.h>
#include <Engine/Core/Application/Window/Main/Factory/MainWindowFactory.h>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Friendly_BehaviourTree.h"

namespace Editor::Npc::Friendly
{
    class FriendlyNpcBehaviourWindow final : public NanamiEngine::Core::MainWindow::MainWindowBase<GameCore::Npc::Friendly::BehaviourTree>
    {
    public:
        explicit FriendlyNpcBehaviourWindow();

    private:
        void OnSave() override;
        void OnDrawGui(NanamiEngine::Core::MainWindow::MainWindowDrawGuiContext context) override;
        void OnUpdate() override;
    };
    
    REGISTER_MAIN_WINDOW(FriendlyNpcBehaviourWindow, "Behaviour Tree");
}
