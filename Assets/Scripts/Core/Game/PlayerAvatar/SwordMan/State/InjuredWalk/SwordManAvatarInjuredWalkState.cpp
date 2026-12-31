#include "SwordManAvatarInjuredWalkState.h"

#include <Engine/Module/Physics/Engine_Physics_Physics.h>
#include "Data/PlayerAvatar/Resource/Data_SwordManAvatarResource.h"
#include "Scripts/Core/Game/PlayerAvatar/Input/PlayerAvatarInput_void.h"

namespace GameCore::PlayerAvatar::SwordMan::State
{
    void SwordManAvatarInjuredWalkState::DoEnter()
    {
        StatusEvent().InvokeOnMove();
        ResetMoveSpeedFromVelocity(moveSpeed_);
        footstep_ = {};
    }

    void SwordManAvatarInjuredWalkState::DoFixedUpdate()
    {
        MoveForward(
            moveSpeed_,
            Status().GetWalkSpeed(),
            Resources().WalkAccelerationTime_secs(),
            Resources().WalkDecelerationTime_secs());
    }

    void SwordManAvatarInjuredWalkState::DoUpdate()
    {
        TryEmitFootstep(footstep_, Resources().WalkFootstepSounds());

        UpdateLockOn();
        if (!UpdateItemPouchInput())
            UpdateTransitions();
    }

    void SwordManAvatarInjuredWalkState::VisitTransitions(ISwordManAvatarTransitionVisitor& visitor) const
    {
        visitor.Automatic(SwordManAvatarStateType::Hurt, Status().IsDamaged());
        visitor.Automatic(SwordManAvatarStateType::Walk, !Status().IsInjured());
        visitor.OnInput(SwordManAvatarStateType::Idle, SwordManAvatarInput::Move, PlayerAvatarInputPhase::NotHolding, true);
        visitor.OnInput(Status().IsInjured() ? SwordManAvatarStateType::InjuredRun : SwordManAvatarStateType::Run,
                        SwordManAvatarInput::Run, PlayerAvatarInputPhase::Holding, Status().CanRun());
        visitor.OnInput(SwordManAvatarStateType::Jump, SwordManAvatarInput::Jump, PlayerAvatarInputPhase::Pressed, Status().CanJump());
        visitor.OnInput(SwordManAvatarStateType::AvoidRolling, SwordManAvatarInput::AvoidRolling, PlayerAvatarInputPhase::Pressed, Status().CanAvoidRolling());
        visitor.Action(SwordManAvatarStateAction::Move, true);
        VisitLockOnAction(visitor);
        visitor.Action(SwordManAvatarStateAction::CycleItem, true);
        visitor.Action(SwordManAvatarStateAction::UseItem, Status().Pouch().CanUseSelected());
        VisitNormalAttackPress(visitor);
        visitor.Automatic(SwordManAvatarStateType::UseCanon, Conditions().CanUseCannon());
        visitor.Automatic(SwordManAvatarStateType::Floating, !Conditions().IsGround());
    }

    void SwordManAvatarInjuredWalkState::DoExit()
    {
    }
}
