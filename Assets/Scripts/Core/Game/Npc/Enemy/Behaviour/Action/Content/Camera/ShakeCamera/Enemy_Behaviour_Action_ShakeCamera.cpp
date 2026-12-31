#include "Enemy_Behaviour_Action_ShakeCamera.h"

#include <Packages/Cinemachine/VirtualCamera/Behaviour/Shake/ShakeCameraBehaviour.h>
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::ShakeCamera::DoTick(const TickContext& context)
    {
        NanamiEngine::CineMachine::Behaviour::ShakeCameraBehaviour::ShakeMainCamera(intensity_, duration_);

        // NOTE: 権威側限定Tickなら、他ピア自身のカメラも同じ強さ/長さで揺らす
        if (context.IsNetworkAuthority())
        {
            GameCore::Network::ShakeCameraRpc::Send(
                context.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable, intensity_, duration_);
        }

        return TickStatus::Success;
    }

    void Action::ShakeCamera::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("intensity_", intensity_);
        LibCore::ImGuiHelper::OnDrawInputField("duration_", duration_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::ShakeCamera, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
