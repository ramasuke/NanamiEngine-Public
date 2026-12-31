#include "Friendly_Behaviour_Action_GameObjectInstantaite.h"

#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/TickStatus/Friendly_Behaviour_TickStatus.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Friendly::Behaviour
{
    TickStatus Action::GameObjectInstantiate::DoTick(const TickContext& context)
    {
        const auto npcPos = context.NpcTransform().GetWorldPos();
        const auto npcRot = context.NpcTransform().GetWorldRot();

        const glm::vec3 rotatedOffset = npcRot * offset_;

        const glm::vec3 spawnPos =
            useAbsolutePosition_
            ? offset_
            : npcPos + rotatedOffset;

        const auto instance = NanamiEngine::Scene::GameObject::Instantiate(
            prefab_.get(),
            spawnPos
        ).lock();

        if (instance)
        {
            if (inheritRotation_)
            {
                instance->Transform().SetWorldRot(npcRot);
            }
        }

        return TickStatus::Success;
    }

    void Action::GameObjectInstantiate::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("offset_", offset_);
        LibCore::ImGuiHelper::OnDrawInputField("useAbsolutePosition_", useAbsolutePosition_);
        LibCore::ImGuiHelper::OnDrawInputField("inheritRotation_", inheritRotation_);
        LibCore::ImGuiHelper::OnDrawInputField("prefab_", prefab_);
    }

}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Friendly::Behaviour::Action::GameObjectInstantiate, GameCore::Npc::Friendly::Behaviour::ActionBase);
#pragma endregion
