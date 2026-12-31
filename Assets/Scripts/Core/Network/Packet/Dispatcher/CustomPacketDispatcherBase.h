#pragma once
#include <Engine/Core/Network/Packet/Dispatcher/Packet_Dispatch_PacketDispatcherBase.h>
#include <Engine/Core/Network/IPacketSender.h>

namespace NanamiEngine::Core::Network
{
    class DefaultPacketDispatcher;
}

namespace GameCore::Network
{
    class CustomDispatcherBase : public NanamiEngine::Core::Network::PacketDispatcherBase
    {
    public:
        explicit CustomDispatcherBase(
            NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
            const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
            NanamiEngine::Core::Network::IPacketSender& packetSender);
        virtual ~CustomDispatcherBase() = default;

        [[nodiscard]] NanamiEngine::Core::Network::DefaultPacketDispatcher& DefaultDispatch() const { return defaultDispatchers_; }

    protected:
        [[nodiscard]] NanamiEngine::Core::Network::IPacketSender& PacketSender() const { return packetSender_; }

        // NOTE: Server/Client 共通のゲームロジック
        virtual void OnReceive(const NanamiEngine::Core::Network::Packet& packet) = 0;

    private:
        NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers_;
        NanamiEngine::Core::Network::IPacketSender& packetSender_;
    };
}
