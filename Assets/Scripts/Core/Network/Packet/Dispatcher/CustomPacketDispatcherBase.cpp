#include "CustomPacketDispatcherBase.h"

namespace GameCore::Network
{
    CustomDispatcherBase::CustomDispatcherBase(
        NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
        const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
        NanamiEngine::Core::Network::IPacketSender& packetSender)
        : PacketDispatcherBase(playerIdProvider, packetSender)
        , defaultDispatchers_(defaultDispatchers)
        , packetSender_(packetSender)
    {
    }
}
