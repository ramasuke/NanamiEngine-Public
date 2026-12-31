#include "Friendly_Behaviour_Action_Position.h"

#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/TickContext/Friendly_Behaviour_TickContext.h"

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    glm::vec3 Position::get(const TickContext& context) const
    {
        switch (mode_)
        {
        case Mode::AbsolutePosition:
            return offset_;

        case Mode::TargetObject:
            {
                return targetObject_->Transform().GetWorldPos() + offset_;
            }

        case Mode::EnemyOffset:
        default:
            {
                const auto enemyPos = context.NpcTransform().GetWorldPos();
                const auto enemyRot = context.NpcTransform().GetWorldRot();
                return enemyPos + enemyRot * offset_;
            }
        }
    }

    void Position::OnDrawGui()
    {
        const char* items[] = {"EnemyOffset", "AbsolutePosition", "TargetObject"};
        int current = static_cast<int>(mode_);
        if (ImGui::Combo("Mode", &current, items, IM_ARRAYSIZE(items)))
        {
            mode_ = static_cast<Mode>(current);
        }

        LibCore::ImGuiHelper::OnDrawInputField("offset_", offset_);
        if (mode_ == Mode::TargetObject)
        {
            LibCore::ImGuiHelper::OnDrawInputField("targetObject_", targetObject_);
        }
    }
}
