#include "CustomPacketDispatcherGroup.h"

#include <Engine/Core/Network/Packet/Dispatcher/Packet_PacketDispatcherGroup.h>
#include "Scripts/Core/Network/Packet/Custom_PacketType.h"

namespace GameCore::Network
{
    CustomDispatcherGroup::CustomDispatcherGroup(
        NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
        NanamiEngine::Core::Network::IPacketSender& packetSender,
        const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
        NanamiEngine::Module::Asset::PlayerAvatarFactory& playerAvatarFactory,
        NanamiEngine::Module::Asset::EnemyFactory& enemyFactory)
        : spawnPlayerDispatcher_(defaultDispatchers, playerIdProvider, packetSender, playerAvatarFactory)
        , enemySpawnDispatcher_(defaultDispatchers, playerIdProvider, packetSender, enemyFactory)
    {
    }

    void CustomDispatcherGroup::DispatchReceivedPacket(const NanamiEngine::Core::Network::Packet& packet)
    {
        const auto customType = static_cast<EPacketType>(packet.Type());
        switch (customType)
        {
        case EPacketType::SpawnPlayerAvatar:
            spawnPlayerDispatcher_.ReceivePacket(packet);
            break;
        case EPacketType::SpawnEnemy:
            enemySpawnDispatcher_.ReceivePacket(packet);
            break;
        }
    }
}
