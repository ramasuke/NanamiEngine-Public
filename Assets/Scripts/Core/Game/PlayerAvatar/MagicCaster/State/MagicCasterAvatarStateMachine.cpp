#include "MagicCasterAvatarStateMachine.h"

#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/AvoidRolling/MagicCasterAvatarAvoidRollingState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Cast/MagicCasterAvatarCastState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Chatting/MagicCasterAvatarChattingState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Death/MagicCasterAvatarDeathState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/DisableState/MagicCasterAvatarDisableState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Floating/MagicCasterAvatarFloatingState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Hurt/MagicCasterAvatarHurtState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Idle/MagicCasterAvatarIdleState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Jump/MagicCasterAvatarJumpState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Run/MagicCasterAvatarRunState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/UseItem/MagicCasterAvatarUseItemState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/Walk/MagicCasterAvatarWalkState.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/WarpIn/MagicCasterAvatarWarpInState.h"

#include "Scripts/GamePlay/PlayerAvatar/MagicCaster/MagicCasterAvatar.h"

namespace GameCore::PlayerAvatar::MagicCaster
{
    namespace
    {
        // NOTE: ArmStretch/GetUp に相当するStateが無いので、演出は棒立ちで通す
        MagicCasterAvatarStateType ToMagicCasterEventSceneState(const EventSceneStateType type)
        {
            switch (type)
            {
            case EventSceneStateType::Walk:   return MagicCasterAvatarStateType::Walk;
            case EventSceneStateType::WarpIn: return MagicCasterAvatarStateType::WarpIn;
            case EventSceneStateType::Idle:
            case EventSceneStateType::ArmStretch:
            case EventSceneStateType::GetUp: return MagicCasterAvatarStateType::Idle;
            }
            return MagicCasterAvatarStateType::Idle;
        }
    }

    MagicCasterAvatarStateMachine::MagicCasterAvatarStateMachine(
        StatesFactory factory,
        const MagicCasterAvatarStateType initialState,
        const MagicCasterAvatarStateType disableState,
        const bool isEnable)
        : PlayerAvatarStateMachineBase(std::move(factory), initialState, disableState, isEnable)
        , magicCasterCurrentState_(nullptr)
    {
        baseStateSubscription_.Set(PlayerAvatarStateMachineBase::CurrentState()
            .Subscribe([this](const std::shared_ptr<IPlayerAvatarState>& state)
            {
                magicCasterCurrentState_.OnNext(
                    std::dynamic_pointer_cast<MagicCasterAvatarStateBase>(state));
            }));
    }

    void MagicCasterAvatarStateMachine::OnChangeState(MagicCasterAvatarStateType type) { Base::OnChangeState(type); }
    void MagicCasterAvatarStateMachine::OnChangeState(const EventSceneStateType type) { Base::OnChangeState(ToMagicCasterEventSceneState(type)); }

    NanamiEngine::R4::Observable<std::shared_ptr<MagicCasterAvatarStateBase>> MagicCasterAvatarStateMachine::CurrentState() const
    {
        return magicCasterCurrentState_.AsObservable();
    }

    std::shared_ptr<const MagicCasterAvatarStateBase> MagicCasterAvatarStateMachine::CurrentStateValue() const
    {
        return magicCasterCurrentState_.Value();
    }

    bool MagicCasterAvatarStateMachine::YieldsToControlLock() const
    {
        const auto state = CurrentStateValue();
        return state && state->ControlAcceptance() != PlayerAvatarControlAcceptance::None;
    }

    std::unique_ptr<MagicCasterAvatarStateMachine> CreateStateMachine(
          const std::shared_ptr<MagicCasterAvatarStatus     >& status
        , const std::shared_ptr<MagicCasterAvatarInputAction>& input
        , const std::shared_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar>& playerAvatar
        , const std::weak_ptr<PlayerAvatarCameraGroupBase>& cameraGroup
        , const bool isEnable)
    {
        auto context = std::make_shared<MagicCasterAvatarStateContext>(
            status,
            input,
            playerAvatar->Entity(),
            cameraGroup,
            playerAvatar->CastPoint(),
            playerAvatar->Resources(),
            std::static_pointer_cast<Magic::IMagicCaster>(playerAvatar),
            playerAvatar->CatchLockOnDetectionArea(),
            playerAvatar->CatchSuccessAvoidRollingParticle()
        );

        auto stateMachine = std::make_unique<MagicCasterAvatarStateMachine>(
            [context](MagicCasterAvatarStateMachine::OnChangeStateCallback callback)
                -> MagicCasterAvatarStateMachine::StateMap
            {
                using namespace State;
                const MagicCasterAvatarStateArgs args(context, callback);
                return {
                    {MagicCasterAvatarStateType::Disable,  std::make_shared<DisableState>(args)},
                    {MagicCasterAvatarStateType::Idle,     std::make_shared<IdleState>   (args)},
                    {MagicCasterAvatarStateType::Walk,     std::make_shared<WalkState>   (args)},
                    {MagicCasterAvatarStateType::Run,      std::make_shared<RunState>    (args)},
                    {MagicCasterAvatarStateType::Jump,     std::make_shared<JumpState>   (args)},
                    {MagicCasterAvatarStateType::Floating, std::make_shared<FloatingState>(args)},
                    {MagicCasterAvatarStateType::Cast,     std::make_shared<CastState>   (args)},
                    {MagicCasterAvatarStateType::Hurt,     std::make_shared<HurtState>   (args)},
                    {MagicCasterAvatarStateType::Death,    std::make_shared<DeathState>  (args)},
                    {MagicCasterAvatarStateType::Chatting, std::make_shared<ChattingState>(args)},
                    {MagicCasterAvatarStateType::AvoidRolling, std::make_shared<AvoidRollingState>(args)},
                    {MagicCasterAvatarStateType::UseItemDrink, std::make_shared<UseItemState>(args, MagicCaster::AnimationType::ItemDrink)},
                    {MagicCasterAvatarStateType::UseItemEat,   std::make_shared<UseItemState>(args, MagicCaster::AnimationType::ItemEat  )},
                    {MagicCasterAvatarStateType::UseItemPlace, std::make_shared<UseItemState>(args, MagicCaster::AnimationType::ItemPlace)},
                    {MagicCasterAvatarStateType::WarpIn,       std::make_shared<WarpInState> (args)},
                };
            },
            MagicCasterAvatarStateType::Idle,
            MagicCasterAvatarStateType::Disable,
            isEnable
        );
        status->SetStateMachine(*stateMachine);
        return stateMachine;
    }
}
