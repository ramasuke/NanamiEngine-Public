#include "Friendly_Behaviour_Action_SetEnableChatIcon.h"

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>
#include "Scripts/GamePlay/Ui/BillBoardNpcChatIcon/BillBoardNpcChatIcon.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Friendly::Behaviour
{
    TickStatus Action::SetEnableShowChatIcon::DoTick(
        const TickContext& context)
    {
        if (isShow_)
        {
            context.OwnChatIcon().Show(
                chattableIcon_,
                chattingIcon_,
                surpriseIcon_);
        }
        else
        {
            context.OwnChatIcon().Hide();
        }
        return TickStatus::Success;
    }

    void Action::SetEnableShowChatIcon::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("isShow_", isShow_);
        LibCore::ImGuiHelper::OnDrawInputField("chattableIcon_", chattableIcon_);
        LibCore::ImGuiHelper::OnDrawInputField("chattingIcon_", chattingIcon_);
        LibCore::ImGuiHelper::OnDrawInputField("surpriseIcon_", surpriseIcon_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Friendly::Behaviour::Action::SetEnableShowChatIcon, GameCore::Npc::Friendly::Behaviour::ActionBase);
#pragma endregion
