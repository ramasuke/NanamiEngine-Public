#pragma once
#include <Engine/Core/Application/Window/Main/MainWindowBase.h>
#include <Engine/Core/Application/Window/Main/Factory/MainWindowFactory.h>
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Enemy_BehaviourTree.h"

namespace Editor::Npc::Enemy
{
    class EnemyNpcBehaviourWindow final : public NanamiEngine::Core::MainWindow::MainWindowBase<GameCore::Npc::Enemy::BehaviourTree>
    {
    public:
        explicit EnemyNpcBehaviourWindow();

    private:
        void OnSave() override;
        void OnDrawGui(NanamiEngine::Core::MainWindow::MainWindowDrawGuiContext context) override;
        void OnUpdate() override;
    };
    
    REGISTER_MAIN_WINDOW(EnemyNpcBehaviourWindow, "Behaviour Tree");
}
