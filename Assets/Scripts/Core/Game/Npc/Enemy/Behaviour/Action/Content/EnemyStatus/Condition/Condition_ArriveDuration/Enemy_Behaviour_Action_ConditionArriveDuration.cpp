#include "Enemy_Behaviour_Action_ConditionArriveDuration.h"

#include "Scripts/Core/Game/Npc/Enemy/Status/EnemyStatus.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::ConditionArriveDuration::DoTick(
        const TickContext& context)
    {
        if (context.EnemyStatus()->Get().ArriveDuration_secs() >= arriveDuration_secs_)
        {
             return TickStatus::Success;
        }
        return TickStatus::Failure;
    }
    
    void Action::ConditionArriveDuration::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("arriveDuration_secs_", arriveDuration_secs_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::ConditionArriveDuration, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
