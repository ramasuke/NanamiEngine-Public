#include "Coroutine_WaitYield.h"

#include "Engine/Core/Coroutine/Scheduler/CoroutineScheduler.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"

namespace Coroutine
{
    void WaitYield::await_suspend(const std::coroutine_handle<> parentHandle)
    {
        parentHandle_ = parentHandle;

        NanamiEngine::Core::Application::ApplicationBase::GameWindow()
            ->LifeCycle().Coroutine()
            ->RegisterTickable(this);
    }

    void WaitYield::Tick(float)
    {
        completed_ = true;
    }
}