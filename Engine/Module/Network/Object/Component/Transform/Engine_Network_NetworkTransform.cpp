#include "Engine_Network_NetworkTransform.h"

#include "Engine/Module/Network/Object/Component/GameObject/Engine_Network_NetworkGameObject.h"
#include "Engine/Core/Network/Packet/Dispatcher/Packet_PacketDispatcherGroup.h"
#include "Engine/Module/Network/Engine_Network_NetworkRunner.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Network
{
    void NetworkTransform::NetworkedTick()
    {
        if (!HasStateAuthority())
            return;

        // NOTE: NetworkComponent だけで NetworkGameObject を持たない子ノードでも落ちないよう、自身の ID を使う
        const auto id = GetNetworkObjectId();

        NetworkRunner()
            .DefaultDispatcher()
            .SyncTransform()
            .DispatchSendPacket(id, Transform().GetWorldPos(), Transform().GetWorldRot());
    }

    void NetworkTransform::OnDrawGui()
    {
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace Network = NanamiEngine::Module::Network;
ENGINE_REGISTER_COMPONENT(Network::NetworkTransform);
#pragma endregion
