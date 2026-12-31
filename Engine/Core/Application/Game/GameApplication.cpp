#include "GameApplication.h"

#include <DxLib.h>
#include <string>

#include "Engine/Core/Application/LifeCycle/ApplicationLifeCycle.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Module/SafeExecute/Engine_Module_SafeExecute.h"

namespace NanamiEngine::Core::Application::Game
{
    GameApplication::GameApplication()
    {
        // NOTE: ゲーム側が独自のカーソルを描くので OS のカーソルは消す
        SetMouseDispFlag(FALSE);
        GameWindow()->Play();
    }

    void GameApplication::OnFrame()
    {
        std::string frameErrorMessage;
        if (!Module::SafeExecutor::Execute([this]()
            {
                ApplicationLifeCycle_().OnUpdate();
                GetMainWindow()->OnUpdate();
            }, frameErrorMessage))
        {
            Module::LogError("[Frame] " + frameErrorMessage);
        }

        RenderVertex();
    }

    void GameApplication::OnExit()
    {
    }
}
