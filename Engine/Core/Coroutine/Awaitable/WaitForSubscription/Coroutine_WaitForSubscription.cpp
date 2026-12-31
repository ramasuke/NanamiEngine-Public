#include "Coroutine_WaitForSubscription.h"

#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Core/Coroutine/Scheduler/CoroutineScheduler.h"

namespace Coroutine
{
    WaitForSubscription::WaitForSubscription(NanamiEngine::R4::CancellationToken token)
        : token_(std::move(token))
    {
        token_.Register([this]
        {
            isReady_ = true;
        });
    }

    bool WaitForSubscription::await_ready() const noexcept
    {
        return isReady_;
    }

    void WaitForSubscription::await_suspend(const std::coroutine_handle<> parentHandle)
    {
        parentHandle_ = parentHandle;
        
        NanamiEngine::Core::Application::ApplicationBase::GameWindow()
            ->LifeCycle().Coroutine()
            ->RegisterEvent(this);
    }
}