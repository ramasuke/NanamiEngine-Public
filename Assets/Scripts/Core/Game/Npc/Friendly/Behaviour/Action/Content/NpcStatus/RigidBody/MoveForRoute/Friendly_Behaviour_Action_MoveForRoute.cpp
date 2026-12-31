#include "Friendly_Behaviour_Action_MoveForRoute.h"

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>
#include <glm/gtc/quaternion.hpp>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace
{
    void RotateTowardsDirY(
        NanamiEngine::Module::GameObject::Transform& transform,
        const glm::vec3& direction,
        const float rotateSpeed)
    {
        glm::vec3 targetForward(direction.x, 0.0f, direction.z);
        if (glm::length2(targetForward) < 0.0001f)
            return;

        targetForward = glm::normalize(targetForward);

        glm::vec3 currentForward =
            transform.GetWorldRot() * glm::vec3(0, 0, -1);

        currentForward.y = 0.0f;

        if (glm::length2(currentForward) < 0.0001f)
            return;

        currentForward = glm::normalize(currentForward);

        const float dot = glm::dot(currentForward, targetForward);
        const glm::quat currentRot = transform.GetWorldRot();

        if (dot > 0.9999f)
            return;

        glm::quat targetRot;

        if (dot < -0.9999f)
        {
            // NOTE: 正反対は回転軸が定まらないので Y 軸で回す
            targetRot =
                glm::angleAxis(glm::pi<float>(), glm::vec3(0, 1, 0)) *
                currentRot;
        }
        else
        {
            targetRot =
                glm::rotation(currentForward, targetForward) *
                currentRot;
        }

        const float angleDiff = glm::angle(targetRot * glm::inverse(currentRot));
        const float maxStep   = rotateSpeed * NanamiEngine::Time::DeltaTime();

        const float t = glm::min(1.0f, maxStep / angleDiff);

        transform.SetWorldRot(glm::slerp(currentRot, targetRot, t));
    }
}

namespace GameCore::Npc::Friendly::Behaviour
{
    TickStatus Action::MoveForRoute::DoTick(const TickContext& context)
    {
        const auto& rigidBody = context.NpcRigidBody();

        const auto& route = moveRoute_->Get();
        if (route.empty())
            return TickStatus::Failure;

        const glm::vec3 currentPos = context.NpcTransform().GetWorldPos();
        const glm::vec3 targetPos  = route[currentRouteIndex_];

        glm::vec3 toTarget = targetPos - currentPos;
        toTarget.y = 0.0f;

        const float distance = glm::length(toTarget);
        if (distance <= arriveDistance_)
        {
            currentRouteIndex_++;

            if (currentRouteIndex_ >= static_cast<int>(route.size()))
            {
                rigidBody.SetLinearVelocity(glm::vec3(0.0f));
                currentRouteIndex_ = 0;
                return TickStatus::Success;
            }

            return TickStatus::Running;
        }

        RotateTowardsDirY(
            context.NpcTransform(),
            toTarget,
            turnRotateSpeed_
        );

        const glm::vec3 moveDir = glm::normalize(toTarget);

        glm::vec3 velocity = rigidBody.LinearVelocity();
        velocity.x = moveDir.x * moveSpeed_.AsPrimitive();
        velocity.z = moveDir.z * moveSpeed_.AsPrimitive();

        rigidBody.SetLinearVelocity(velocity);

        return TickStatus::Running;
    }

    void Action::MoveForRoute::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("moveRoute_", moveRoute_);
        LibCore::ImGuiHelper::OnDrawInputField("moveSpeed_", moveSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("turnRotateSpeed_", turnRotateSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("arriveDistance_", arriveDistance_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Friendly::Behaviour::Action::MoveForRoute, GameCore::Npc::Friendly::Behaviour::ActionBase);
#pragma endregion
