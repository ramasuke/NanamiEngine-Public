#pragma once
#include "Scripts/Core/Network/Packet/Dispatcher/Module/SpawnPlayer/Packet_Dispatch_SpawnPlayer.h"
#include "Scripts/Core/Network/Packet/Dispatcher/Module/SpawnEnemy/Packet_Dispatch_SpawnEnemy.h"

namespace NanamiEngine::Core::Network
{
    class DefaultPacketDispatcher;
}

namespace NanamiEngine::Core::Network
{
    struct Packet;
}

namespace NanamiEngine::Core::Network
{
    class IPlayerIdProvider;
}

namespace NanamiEngine::Core::Network
{
    class IPacketSender;
}

namespace GameCore::Network
{
    class CustomDispatcherGroup final
    {
    public:
        explicit CustomDispatcherGroup(
            NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
            NanamiEngine::Core::Network::IPacketSender& packetSender,
            const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
            NanamiEngine::Module::Asset::PlayerAvatarFactory& playerAvatarFactory,
            NanamiEngine::Module::Asset::EnemyFactory& enemyFactory);

        void DispatchReceivedPacket(const NanamiEngine::Core::Network::Packet& packet);

        [[nodiscard]] SpawnPlayerDispatcher&       SpawnPlayer()       { return spawnPlayerDispatcher_; }
        [[nodiscard]] EnemySpawnDispatcher&        SpawnEnemy()        { return enemySpawnDispatcher_; }

    private:
        SpawnPlayerDispatcher      spawnPlayerDispatcher_;
        EnemySpawnDispatcher       enemySpawnDispatcher_;
    };
}
