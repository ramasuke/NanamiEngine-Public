#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include "Scripts/Core/Game/PlayerAvatar/IPlayerAvatar.h"
#include "Scripts/Core/Game/PlayerAvatar/Status/IPlayerAvatarStatus.h"

namespace
{
    struct WakeUpPlayerRpcRegistration
    {
        WakeUpPlayerRpcRegistration()
        {
            GameCore::Network::WakeUpPlayerRpc::OnTargeted<GameCore::IPlayerAvatar>(
                [](GameCore::IPlayerAvatar& avatar)
                {
                    if (!avatar.PlayerStatus().IsDowned())
                        return;
                    avatar.PlayerStatus().Revive();
                    avatar.GetEventSceneStateMachine().OnChangeState(
                        GameCore::PlayerAvatar::EventSceneStateType::GetUp);
                },
                NanamiEngine::Module::Network::RpcOwnershipFilter::OnlyIfOwner);
        }
    };
    static WakeUpPlayerRpcRegistration s_wakeUpPlayerRpcRegistration;
}
