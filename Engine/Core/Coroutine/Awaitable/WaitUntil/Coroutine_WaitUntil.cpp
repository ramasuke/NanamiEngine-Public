#include "Coroutine_WaitUntil.h"

#include "Engine/Core/Coroutine/Scheduler/CoroutineScheduler.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"

namespace Coroutine
{
    WaitUntil::WaitUntil(std::function<bool()> condition)
        : condition_(std::move(condition))
    {
    }

    bool WaitUntil::await_ready() const noexcept
    {
        return condition_();
    }

    void WaitUntil::await_suspend(const std::coroutine_handle<> parentHandle)
    {
        parentHandle_ = parentHandle;

        NanamiEngine::Core::Application::ApplicationBase::GameWindow()
            ->LifeCycle().Coroutine()
            ->RegisterTickable(this);
    }

    void WaitUntil::Tick(float)
    {
    }
}
