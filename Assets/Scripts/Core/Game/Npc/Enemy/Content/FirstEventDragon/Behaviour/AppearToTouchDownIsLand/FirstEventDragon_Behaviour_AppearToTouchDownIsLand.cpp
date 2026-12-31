#include "FirstEventDragon_Behaviour_AppearToTouchDownIsLand.h"

#include <Engine/Core/Coroutine/Coroutine.h>
#include <Engine/Core/Coroutine/Awaitable/WaitForTween/Coroutine_WaitForTween.h>
#include <Engine/Module/Component/Animator/Animator.h>
#include <Engine/LibCore/Tween/Ease/Ease.h>
#include "Scripts/Core/Game/Npc/Enemy/Content/FirstEventDragon/Animation/FirstEventDragon_AnimationType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::FirstEventDragon
{
    Behaviour::TickStatus AppearToTouchDownIsLand::DoTick(const Behaviour::Action::TickContext& context)
    {
        if (isFinished_)
        {
            isRunning_  = false;
            isFinished_ = false;
            return Behaviour::TickStatus::Success;
        }
        
        if (!isRunning_)
        {
            isRunning_ = true;
            Coroutine::StartCoroutine(AppearToTouchDownIsLandAsync(context));
        }
        return Behaviour::TickStatus::Running;
    }

    Coroutine::Task<void> AppearToTouchDownIsLand::AppearToTouchDownIsLandAsync(const Behaviour::Action::TickContext context)
    {
        co_await ToDestroyAirShipMovieAsync(context);
        co_await ToTouchDownIsLandAsync    (context);
        isFinished_ = true;
    }

    Coroutine::Task<void> AppearToTouchDownIsLand::ToDestroyAirShipMovieAsync(const Behaviour::Action::TickContext context)
    {
        for (const auto& throughRoute : toDestroyAirShipRoute_->Get())
        {
            co_await StartTween(throughRoute, context);
        }
    }

    Coroutine::Task<void> AppearToTouchDownIsLand::ToTouchDownIsLandAsync(const Behaviour::Action::TickContext context)
    {
        for (const auto& throughRoute : toTouchDownIsLandRoute_->Get())
        {
            co_await StartTween(throughRoute, context);
        }
    }

    Coroutine::Task<void> AppearToTouchDownIsLand::StartTween(
        const Data::EventNpcWalkingRoute::RoutePoint& throughRoute, const Behaviour::Action::TickContext context)
    {
        const auto tween = tweeny::from(context.EnemyTransform().GetWorldPos())
                           .to(throughRoute.Position())
                           .during(throughRoute.Duration_msecs())
                           .via(LibCore::Tween::Ease(LibCore::EaseType::Linear));
        
        co_await Coroutine::WaitForTween(context.EnemyTransform(), tween);
    }

    void AppearToTouchDownIsLand::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("toDestroyAirShipRoute_", toDestroyAirShipRoute_);
        LibCore::ImGuiHelper::OnDrawInputField("toTouchDownIsLandRoute_", toTouchDownIsLandRoute_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::FirstEventDragon::AppearToTouchDownIsLand, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
