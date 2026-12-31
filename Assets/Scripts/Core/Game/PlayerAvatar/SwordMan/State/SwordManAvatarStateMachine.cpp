#include "SwordManAvatarStateMachine.h"

#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/ArmStretch/SwordManAvatarArmStretchState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Charge/SwordManAvatarChargeAttackChargingState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Charge/SwordManAvatarChargeAttackReleaseState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Counter/SwordManAvatarCounterAttackState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Dash/SwordManAvatarDashAttackState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Jump/SwordManAvatarJumpAttackAirState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Jump/SwordManAvatarJumpAttackLandState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Attack/Normal/SwordManAvatarNormalAttackState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/AttackedShocked/SwordManAvatar_AttackedShockedState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/AvoidRolling/SwordManAvatar_AvoidRolling.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Chatting/SwordManAvatarChattingState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/ClimbToTop/SwordManAvatarStateClimbToTop.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Death/SwordManAvatar_DeathState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/DisableState/SwordManAvatar_DisableState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Down/SwordManAvatar_DownState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/FallDown/SwordManAvatar_FallDownState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Floating/FloatingState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/GetUp/SwordManAvatar_GetUpState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Hurt/SwordManAvatar_HurtState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Idle/SwordManAvatarIdleState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Jump/SwordManAvatarJumpState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/InjuredRun/SwordManAvatarInjuredRunState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/InjuredWalk/SwordManAvatarInjuredWalkState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Run/SwordManAvatarRunState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/UseCanon/SwordManAvatarUseCanonState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/UseItem/SwordManAvatarUseItemState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/WakeUp/SwordManAvatar_WakeUpState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Walk/SwordManAvatarWalkState.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/WarpIn/SwordManAvatar_WarpInState.h"

#include "Scripts/GamePlay/PlayerAvatar/SwordMan/SwordManAvatar.h"

namespace GameCore::PlayerAvatar::SwordMan
{
    namespace
    {
        SwordManAvatarStateType ToSwordManEventSceneState(const EventSceneStateType type)
        {
            switch (type)
            {
            case EventSceneStateType::Idle      : return SwordManAvatarStateType::Idle;
            case EventSceneStateType::Walk      : return SwordManAvatarStateType::Walk;
            case EventSceneStateType::ArmStretch: return SwordManAvatarStateType::ArmStretch;
            case EventSceneStateType::WarpIn    : return SwordManAvatarStateType::WarpIn;
            case EventSceneStateType::GetUp     : return SwordManAvatarStateType::GetUp;
            }
            return SwordManAvatarStateType::Idle;
        }
    }

    SwordManAvatarStateMachine::SwordManAvatarStateMachine(
        StatesFactory factory,
        const SwordManAvatarStateType initialState,
        const SwordManAvatarStateType disableState,
        const bool isEnable)
        : PlayerAvatarStateMachineBase(std::move(factory), initialState, disableState, isEnable)
        , swordManCurrentState_(nullptr)
    {
        baseStateSubscription_.Set(PlayerAvatarStateMachineBase::CurrentState()
            .Subscribe([this](const std::shared_ptr<IPlayerAvatarState>& state)
            {
                swordManCurrentState_.OnNext(
                    std::dynamic_pointer_cast<SwordManAvatarStateBase>(state));
            }));
    }

    void SwordManAvatarStateMachine::OnChangeState(SwordManAvatarStateType type) { Base::OnChangeState(type); }
    void SwordManAvatarStateMachine::OnChangeState(const EventSceneStateType type) { Base::OnChangeState(ToSwordManEventSceneState(type)); }

    NanamiEngine::R4::Observable<std::shared_ptr<SwordManAvatarStateBase>> SwordManAvatarStateMachine::CurrentState() const
    {
        return swordManCurrentState_.AsObservable();
    }

    std::shared_ptr<const SwordManAvatarStateBase> SwordManAvatarStateMachine::CurrentStateValue() const
    {
        return swordManCurrentState_.Value();
    }

    bool SwordManAvatarStateMachine::YieldsToControlLock() const
    {
        const auto state = CurrentStateValue();
        return state && state->ControlAcceptance() != PlayerAvatarControlAcceptance::None;
    }

    std::unique_ptr<SwordManAvatarStateMachine> CreateStateMachine(
          const std::shared_ptr<SwordManAvatarStatus     >& status
        , const std::shared_ptr<SwordManAvatarInputAction>& input
        , const std::shared_ptr<GamePlay::PlayerAvatar::SwordMan::SwordManAvatar>& playerAvatar
        , const std::weak_ptr<SwordManAvatarCameraGroup>& cameraGroup
        , const bool isEnable)
    {
        auto context = std::make_shared<SwordManAvatarStateContext>(
            status,
            input,
            playerAvatar->Entity(),
            cameraGroup,
            playerAvatar->CatchNormalAttackArea(),
            playerAvatar->CatchDashAttackArea(),
            playerAvatar->CatchLockOnDetectionArea(),
            playerAvatar->CatchSuccessAvoidRollingParticle(),
            playerAvatar->Resources()
        );

        auto stateMachine = std::make_unique<SwordManAvatarStateMachine>(
            [context](SwordManAvatarStateMachine::OnChangeStateCallback callback)
                -> SwordManAvatarStateMachine::StateMap
            {
                using namespace State;
                const SwordManAvatarStateArgs args(context, callback);
                return {
                    {SwordManAvatarStateType::Disable,            std::make_shared<DisableState>                   (args)},
                    {SwordManAvatarStateType::Idle,               std::make_shared<SwordManAvatarIdleState>         (args)},
                    {SwordManAvatarStateType::Walk,               std::make_shared<SwordManAvatarWalkState>         (args)},
                    {SwordManAvatarStateType::Run,                std::make_shared<SwordManAvatarRunState>          (args)},
                    {SwordManAvatarStateType::Jump,               std::make_shared<SwordManAvatarJumpState>         (args)},
                    {SwordManAvatarStateType::Floating,           std::make_shared<FloatingState>                  (args)},
                    {SwordManAvatarStateType::NormalAttack,       std::make_shared<SwordManAvatarNormalAttackState> (args)},
                    {SwordManAvatarStateType::AttackedShocked,    std::make_shared<AttackedShockedState>            (args)},
                    {SwordManAvatarStateType::DashAttack,         std::make_shared<SwordManAvatarDashAttackState>   (args)},
                    {SwordManAvatarStateType::ClimbToTop,         std::make_shared<SwordManAvatarStateClimbToTop>   (args)},
                    {SwordManAvatarStateType::ArmStretch,         std::make_shared<SwordManAvatarArmStretchState>   (args)},
                    {SwordManAvatarStateType::Chatting,           std::make_shared<SwordManAvatarChattingState>     (args)},
                    {SwordManAvatarStateType::ChargeAttackCharging, std::make_shared<SwordManAvatarChargeAttackChargingState>(args)},
                    {SwordManAvatarStateType::ChargeAttackRelease,  std::make_shared<SwordManAvatarChargeAttackReleaseState> (args)},
                    {SwordManAvatarStateType::Hurt,               std::make_shared<HurtState>                      (args)},
                    {SwordManAvatarStateType::AvoidRolling,       std::make_shared<AvoidRollingState>               (args)},
                    {SwordManAvatarStateType::Death,              std::make_shared<DeathState>                          (args)},
                    {SwordManAvatarStateType::UseCanon,           std::make_shared<SwordManAvatarUseCannonState>         (args)},
                    {SwordManAvatarStateType::InjuredWalk,        std::make_shared<SwordManAvatarInjuredWalkState>       (args)},
                    {SwordManAvatarStateType::InjuredRun,         std::make_shared<SwordManAvatarInjuredRunState>        (args)},
                    {SwordManAvatarStateType::Down,               std::make_shared<DownState>                            (args)},
                    {SwordManAvatarStateType::WakeUp,             std::make_shared<WakeUpState>                          (args)},
                    {SwordManAvatarStateType::FallDown,           std::make_shared<FallDownState>                        (args)},
                    {SwordManAvatarStateType::GetUp,              std::make_shared<GetUpState>                           (args)},
                    {SwordManAvatarStateType::JumpAttackAir,      std::make_shared<SwordManAvatarJumpAttackAirState>     (args)},
                    {SwordManAvatarStateType::JumpAttackLand,     std::make_shared<SwordManAvatarJumpAttackLandState>    (args)},
                    {SwordManAvatarStateType::WarpIn,             std::make_shared<WarpInState>                          (args)},
                    {SwordManAvatarStateType::UseItemDrink,       std::make_shared<UseItemState>(args, SwordMan::AnimationType::ItemDrink)},
                    {SwordManAvatarStateType::UseItemEat,         std::make_shared<UseItemState>(args, SwordMan::AnimationType::ItemEat  )},
                    {SwordManAvatarStateType::UseItemPlace,       std::make_shared<UseItemState>(args, SwordMan::AnimationType::ItemPlace)},
                    {SwordManAvatarStateType::CounterAttack,      std::make_shared<SwordManAvatarCounterAttackState>     (args)},
                };
            },
            SwordManAvatarStateType::Idle,
            SwordManAvatarStateType::Disable,
            isEnable
        );
        status->SetStateMachine(*stateMachine);
        return stateMachine;
    }
}
