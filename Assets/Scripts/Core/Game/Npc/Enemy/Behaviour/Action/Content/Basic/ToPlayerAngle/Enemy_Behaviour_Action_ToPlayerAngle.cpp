#include "Enemy_Behaviour_Action_ToPlayerAngle.h"

#include <cmath>

#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Content/Basic/Common/Enemy_Behaviour_FaceDirection.h"

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::ToPlayerAngle::DoTick(const TickContext& context)
    {
        const auto& transform = context.EnemyTransform();
        glm::vec3 playerPos;
        if (!context.NearestPlayerPosition(transform.GetWorldPos(), playerPos))
            return TickStatus::Failure;

        float angle;
        if (!SignedHorizontalAngleDeg(transform, playerPos - transform.GetWorldPos(), angle))
        return TickStatus::Failure;

        if (useAbsolute_)
            angle = std::abs(angle);
        return minDegree_ <= angle && angle <= maxDegree_ ? TickStatus::Success : TickStatus::Failure;
    }

    void Action::ToPlayerAngle::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("minDegree_", minDegree_);
        LibCore::ImGuiHelper::OnDrawInputField("maxDegree_", maxDegree_);
        LibCore::ImGuiHelper::OnDrawInputField("useAbsolute_", useAbsolute_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::ToPlayerAngle, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
