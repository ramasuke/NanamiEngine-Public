#include "Enemy_Behaviour_Action_PlayBGM.h"

#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::PlayBGM::DoTick(
        const TickContext& context)
    {
        GamePlay::Sound::SoundPlayer::StopAllBgm();
        GamePlay::Sound::SoundPlayer::PlayBgm(bgm_.get());

        // NOTE: 権威側限定Tickなら、他ピアにも同じBGMへ切り替えさせる
        if (bgm_ && context.IsNetworkAuthority())
        {
            GameCore::Network::PlayBgmRpc::Send(
                context.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable, bgm_->GetGuid());
        }

        return TickStatus::Success;
    }

    void Action::PlayBGM::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("bgm_", bgm_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::PlayBGM, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
