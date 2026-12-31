#pragma once
#include <coroutine>
#include <tuple>

#include "Engine/Core/Coroutine/Awaitable/Engine_Coroutine_ITickableWaitable.h"
#include "Engine/Core/Coroutine/Awaitable/TweenClock/Coroutine_TweenClock.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Core/Coroutine/Scheduler/CoroutineScheduler.h"
#include <glm/gtx/quaternion.hpp>
#include <Tweeny/tween.h>

namespace Coroutine
{
    template<typename... Types>
    class WaitForTween final : public ITickableWaitable
    {
    public:
        explicit WaitForTween(NanamiEngine::Module::GameObject::Transform& transformRef,
                              tweeny::tween<Types...> tween)
            : tween_(std::move(tween))
            , transformRef_(transformRef)
        {}

        [[nodiscard]] bool await_ready() const noexcept override
        {
            return tween_.progress() >= 1.0f;
        }

        void await_suspend(const std::coroutine_handle<> parentHandle)
        {
            parentHandle_ = parentHandle;

            NanamiEngine::Core::Application::ApplicationBase::GameWindow()
                ->LifeCycle().Coroutine()
                ->RegisterTickable(this);
        }

        void await_resume() const noexcept {}

        void Tick(const float deltaTime) override
        {
            tween_.step(clock_.Advance(deltaTime));

            ApplyTween(transformRef_, tween_.peek());
        }

        [[nodiscard]] std::coroutine_handle<> CoroutineHandle() const override
        {
            return parentHandle_;
        }

    private:
        tweeny::tween<Types...> tween_;
        TweenClock clock_;
        std::coroutine_handle<> parentHandle_{};
        NanamiEngine::Module::GameObject::Transform& transformRef_;

        static void ApplyTween(NanamiEngine::Module::GameObject::Transform& transform, const glm::vec3& pos)
        {
            transform.SetWorldPos(pos);
        }

        static void ApplyTween(NanamiEngine::Module::GameObject::Transform& transform, const glm::quat& rot)
        {
            transform.SetWorldRot(rot);
        }

        static void ApplyTween(NanamiEngine::Module::GameObject::Transform& transform,
                               const std::tuple<glm::vec3, glm::quat>& values)
        {
            transform.SetWorldPos(std::get<0>(values));
            transform.SetWorldRot(std::get<1>(values));
        }
    };
}