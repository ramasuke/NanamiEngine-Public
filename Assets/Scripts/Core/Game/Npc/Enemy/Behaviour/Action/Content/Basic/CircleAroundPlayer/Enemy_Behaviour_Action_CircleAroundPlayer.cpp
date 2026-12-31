#include "Enemy_Behaviour_Action_CircleAroundPlayer.h"

#include <algorithm>

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/Component/Animator/Animator.h>
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Content/Basic/Common/Enemy_Behaviour_FaceDirection.h"

namespace GameCore::Npc::Enemy::Behaviour
{
    namespace
    {
        // NOTE: 前回の Tick からこれ以上空いたら、途中で打ち切られたとみなして新しく始める
        constexpr float INTERRUPT_GAP_SECS = 0.2f;
    }

    TickStatus Action::CircleAroundPlayer::DoTick(const TickContext& context)
    {
        auto& transform = context.EnemyTransform();
        const glm::vec3 selfPos = transform.GetWorldPos();

        glm::vec3 playerPos;
        if (!context.NearestPlayerPosition(selfPos, playerPos))
            return TickStatus::Failure;

        const float now = NanamiEngine::Time::CurrentTime();
        if (isRunning_ && now - lastTickTime_ > INTERRUPT_GAP_SECS)
            isRunning_ = false;
        lastTickTime_ = now;

        const float delta = NanamiEngine::Time::DeltaTime();

        if (!isRunning_)
        {
            const float lo = (std::min)(minSeconds_, maxSeconds_);
            const float hi = (std::max)(minSeconds_, maxSeconds_);
            duration_secs_ = std::uniform_real_distribution<float>(lo, hi)(rng_);
            direction_     = std::bernoulli_distribution(0.5)(rng_) ? 1.0f : -1.0f;
            during_secs_   = 0.0f;
            stuck_secs_    = 0.0f;
            hasFlipped_    = false;
            isRunning_     = true;
        }
        else if (delta > 0.0f)
        {
            // NOTE: 前フレームに指示した速度に対して実際どれだけ進めたか
            glm::vec3 moved = selfPos - lastPosition_;
            moved.y = 0.0f;
            const float expected = moveSpeed_.AsPrimitive() * delta;
            if (expected > 0.0f && glm::length(moved) < expected * stuckProgressRate_)
                stuck_secs_ += delta;
            else
                stuck_secs_ = 0.0f;

            if (stuck_secs_ >= stuckThreshold_secs_)
            {
                if (hasFlipped_)
                {
                    isRunning_ = false;
                    return TickStatus::Success;
                }
                direction_  = -direction_;
                hasFlipped_ = true;
                stuck_secs_ = 0.0f;
            }
        }
        lastPosition_ = selfPos;

        glm::vec3 toPlayer = playerPos - selfPos;
        toPlayer.y = 0.0f;
        const float distance = glm::length(toPlayer);
        if (distance < 1e-3f)
        {
            isRunning_ = false;
            return TickStatus::Failure;
        }
        const glm::vec3 toPlayerDir = toPlayer / distance;

        float radius = desiredRadius_;
        if (radiusShrinkPerSec_ > 0.0f)
        {
            if (distance <= minRadius_)
            {
                isRunning_ = false;
                return TickStatus::Success;
            }
            radius = (std::max)(desiredRadius_ - radiusShrinkPerSec_ * during_secs_, minRadius_);
        }

        // NOTE: 接線方向 + 半径を保つための補正
        const glm::vec3 tangent = glm::cross(glm::vec3(0, 1, 0), toPlayerDir) * direction_;
        glm::vec3 moveDir = tangent + toPlayerDir * ((distance - radius) * radiusGain_ / (std::max)(radius, 1e-3f));
        moveDir.y = 0.0f;
        if (glm::length2(moveDir) < 1e-6f)
            moveDir = tangent;
        moveDir = glm::normalize(moveDir);

        auto& rigidBody = context.EnemyRigidBody();
        glm::vec3 velocity = moveSpeed_ * moveDir;
        velocity.y = rigidBody.LinearVelocity().y;
        rigidBody.SetLinearVelocity(velocity);

        RotateTowardsHorizontal(transform, moveDir, rotateSpeed_);

        if (animationNumber_ >= 0)
            context.EnemyAnimator().Param<int>(ANIMATOR_PARAM_NAME).Set(animationNumber_);

        during_secs_ += delta;
        if (during_secs_ < duration_secs_)
            return TickStatus::Running;

        isRunning_ = false;
        return TickStatus::Success;
    }

    void Action::CircleAroundPlayer::DoReset()
    {
        isRunning_ = false;
    }

    void Action::CircleAroundPlayer::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("moveSpeed_", moveSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("rotateSpeed_", rotateSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("minSeconds_", minSeconds_);
        LibCore::ImGuiHelper::OnDrawInputField("maxSeconds_", maxSeconds_);
        LibCore::ImGuiHelper::OnDrawInputField("desiredRadius_", desiredRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("radiusGain_", radiusGain_);
        LibCore::ImGuiHelper::OnDrawInputField("animationNumber_", animationNumber_);
        LibCore::ImGuiHelper::OnDrawInputField("radiusShrinkPerSec_", radiusShrinkPerSec_);
        LibCore::ImGuiHelper::OnDrawInputField("minRadius_", minRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("stuckProgressRate_", stuckProgressRate_);
        LibCore::ImGuiHelper::OnDrawInputField("stuckThreshold_secs_", stuckThreshold_secs_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::CircleAroundPlayer, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
