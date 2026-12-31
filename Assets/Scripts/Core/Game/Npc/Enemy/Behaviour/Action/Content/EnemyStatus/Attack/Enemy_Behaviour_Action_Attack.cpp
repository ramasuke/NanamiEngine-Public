#include "Enemy_Behaviour_Action_Attack.h"

#include <algorithm>

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/Component/Animator/Animator.h>
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Content/Basic/Common/Enemy_Behaviour_FaceDirection.h"
#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include "Scripts/Core/Game/Npc/Enemy/AttackArea/Enemy_AttackArea.h"
#include "Enemy_AttackWarning.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::PhysicsAttack::DoTick(const TickContext& context)
    {
        context.EnemyAnimator().Param<int>(ANIMATOR_PARAM_NAME).Set(animationNumber_);
        if (during_secs_ <= 0.0f && animationSound_)
            PlaySound(context, *animationSound_.get());

        const float delta = NanamiEngine::Time::DeltaTime();
        during_secs_ += delta;

        UpdateMovement(context);

        if (!isWarned_ && warning_ && during_secs_ >= std::max(0.0f, normalAttackOccurrenceDuration_secs_ - warning_->WarningLead_secs()))
        {
            FireAttackWarning(context, warning_.get().get(), warningBoneName_, warningBoneOffset_);
            isWarned_ = true;
        }

        if (!isAttacked_ && during_secs_ >= normalAttackOccurrenceDuration_secs_)
        {
            auto& attackArea = context.CatchPrefabObject<AttackArea>(attackAreaName_);
            attackArea.PhysicsAttack(context.EnemyGameObject(), attackPower_);

            // NOTE: 他ピアのAttackArea も発火させる
            if (context.IsNetworkAuthority())
            {
                GameCore::Network::AttackAreaFireRpc::Send(
                    attackArea.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable, attackPower_);
            }
            if (attackSound_)
                PlaySound(context, *attackSound_.get());
            isAttacked_ = true;
        }

        if (during_secs_ >= normalAttackDuration_secs_)
        {
            during_secs_ = 0.0f;
            isAttacked_  = false;
            isWarned_    = false;
            finishedAttackWriteBlackBoard_.Tick(context);
            return TickStatus::Success;
        }

        return TickStatus::Running;
    }

    void Action::PhysicsAttack::DoReset()
    {
        during_secs_ = 0.0f;
        isAttacked_  = false;
        isWarned_    = false;
    }

    void Action::PhysicsAttack::PlaySound(const TickContext& context, const NanamiEngine::Module::Asset::SoundFile& sound) const
    {
        const glm::vec3 position = context.EnemyTransform().GetWorldPos();
        GamePlay::Sound::SoundPlayer::PlaySe(sound, position);

        if (context.IsNetworkAuthority())
            GameCore::Network::PlaySeRpc::Send(context.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable, sound.GetGuid(), position);
    }

    void Action::PhysicsAttack::UpdateMovement(const TickContext& context) const
    {
        const bool isTracking = trackRotateSpeed_ > 0.0f && during_secs_ <= trackEnd_secs_;
        if (!isTracking && lungeSpeed_ <= 0.0f)
            return;

        auto& transform = context.EnemyTransform();
        const glm::vec3 selfPos = transform.GetWorldPos();
        glm::vec3 playerPos;
        const bool hasPlayer = context.NearestPlayerPosition(selfPos, playerPos);

        if (isTracking && hasPlayer)
            RotateTowardsHorizontal(transform, playerPos - selfPos, trackRotateSpeed_);

        if (lungeSpeed_ <= 0.0f)
            return;

        bool isLunging = during_secs_ >= lungeStart_secs_ && during_secs_ <= lungeEnd_secs_;
        if (isLunging && hasPlayer && lungeStopDistance_ > 0.0f)
        {
            glm::vec3 toPlayer = playerPos - selfPos;
            toPlayer.y = 0.0f;
            isLunging = glm::length(toPlayer) > lungeStopDistance_;
        }

        auto& rigidBody = context.EnemyRigidBody();
        glm::vec3 velocity(0.0f);
        if (isLunging)
        {
            glm::vec3 forward = transform.GetWorldRot() * glm::vec3(0, 0, -1);
            forward.y = 0.0f;
            if (glm::length2(forward) > 1e-6f)
                velocity = glm::normalize(forward) * lungeSpeed_;
        }
        velocity.y = rigidBody.LinearVelocity().y;
        rigidBody.SetLinearVelocity(velocity);
    }

    void Action::PhysicsAttack::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("attackAreaName_", attackAreaName_);
        LibCore::ImGuiHelper::OnDrawInputField("attackPower_", attackPower_);
        LibCore::ImGuiHelper::OnDrawInputField("normalAttackOccurrenceDuration_secs_", normalAttackOccurrenceDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("normalAttackDuration_secs_", normalAttackDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("animationNumber_", animationNumber_);
        LibCore::ImGuiHelper::OnDrawInputField("finishedAttackWriteBlackBoard_", finishedAttackWriteBlackBoard_);
        LibCore::ImGuiHelper::OnDrawInputField("attackSound_", attackSound_);
        LibCore::ImGuiHelper::OnDrawInputField("trackRotateSpeed_", trackRotateSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("trackEnd_secs_", trackEnd_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("lungeSpeed_", lungeSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("lungeStart_secs_", lungeStart_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("lungeEnd_secs_", lungeEnd_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("lungeStopDistance_", lungeStopDistance_);
        LibCore::ImGuiHelper::OnDrawInputField("animationSound_", animationSound_);
        LibCore::ImGuiHelper::OnDrawInputField("warning_", warning_);
        LibCore::ImGuiHelper::OnDrawInputField("warningBoneName_", warningBoneName_);
        LibCore::ImGuiHelper::OnDrawInputField("warningBoneOffset_", warningBoneOffset_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::PhysicsAttack, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
