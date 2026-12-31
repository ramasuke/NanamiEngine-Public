#include "Enemy_Behaviour_Action_SetStorm.h"

#include "Scripts/GamePlay/Weather/WeatherService.h"
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::SetStorm::DoTick(const TickContext& context)
    {
        auto* weather = GamePlay::Weather::WeatherService::Instance();
        // NOTE: 天候は演出なので、シーンに WeatherService が無くてもツリーは止めない
        if (!weather)
            return TickStatus::Success;

        // NOTE: 毎 Tick 来ても、同じ目標のままなら設定も RPC もやり直さない
        if (weather->HasStormTarget(intensity_))
            return TickStatus::Success;

        weather->SetStorm(intensity_, blendSeconds_);

        // NOTE: 権威側限定Tickなら、Tickしていない他ピアの空も同じように曇らせる
        if (context.IsNetworkAuthority())
        {
            GameCore::Network::SetStormRpc::Send(
                context.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable, intensity_, blendSeconds_);
        }

        return TickStatus::Success;
    }

    void Action::SetStorm::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("intensity_", intensity_);
        LibCore::ImGuiHelper::OnDrawInputField("blendSeconds_", blendSeconds_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::SetStorm, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
