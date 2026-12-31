#include "Enemy_Behaviour_Action_StartChat.h"

#include <Engine/Core/Coroutine/Coroutine.h>
#include "Scripts/GamePlay/Ui/NpcChatting/Ui_NpcChatting.h"
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::StartChat::DoTick(const TickContext& context)
    {
        if (!chatData_)
            return TickStatus::Failure;

        // WARNING: 毎 Tick 呼ぶと会話が重なって始まり直すので、一度だけ実行されるノードの下に置く
        Coroutine::StartCoroutine(context.ChatUi().OnDisplayChatAsync(displayName_, *chatData_.get()));

        if (context.IsNetworkAuthority())
        {
            GameCore::Network::ChatRpc::Send(
                context.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable, displayName_, chatData_->GetGuid());
        }
        return TickStatus::Success;
    }

    void Action::StartChat::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("displayName_", displayName_);
        LibCore::ImGuiHelper::OnDrawInputField("chatData_", chatData_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::StartChat, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
