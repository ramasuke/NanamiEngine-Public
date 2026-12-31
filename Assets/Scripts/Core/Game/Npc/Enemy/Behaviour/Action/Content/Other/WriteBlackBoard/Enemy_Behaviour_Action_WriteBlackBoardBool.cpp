#include "Enemy_Behaviour_Action_WriteBlackBoardBool.h"

#include <Engine/LibCore/BlackBoard/Group/ParameterGroup.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    TickStatus WriteBlackBoardBool::DoTick(const TickContext& context)
    {
        context.Parameter()->Catch<bool>(keyName_)->Set(value_);
        
        return TickStatus::Success;
    }

    void WriteBlackBoardBool::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("keyName_", keyName_);
        LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::WriteBlackBoardBool, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
