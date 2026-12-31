#include "EnetUDPNetworkSystem.h"

#include "Engine/Module/Exception/Engine_Module_Exception.h"
#include "Engine/Module/GameObject/PrefabGameObject/PrefabGameObject.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Module/Network/Engine_Network_PacketLog.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Configuration/Network/ApplicationConfiguration_Network.h"
#include "Engine/Core/Network/Packet/Codec/Packet_Codec.h"

namespace NanamiEngine::Core::Network
{
    namespace
    {
        void* EncodePeerData(const PlayerId id)
        {
            return reinterpret_cast<void*>(static_cast<uintptr_t>(static_cast<uint8_t>(id.Value())) + 1);
        }

        PlayerId DecodePeerData(const void* data)
        {
            const auto raw = reinterpret_cast<uintptr_t>(data);
            return raw == 0 ? PlayerId::Invalid() : PlayerId(static_cast<int>(raw - 1));
        }
    }

    EnetUDPNetworkSystem::EnetUDPNetworkSystem(const NetworkStartSettings& settings)
        : mode_(settings.mode)
    {
        enet_initialize();

        if (mode_ == Mode::Server)
            StartServer();
        else
            StartClient(settings.host);
    }

    void EnetUDPNetworkSystem::StartServer()
    {
        ENetAddress address{};
        address.host = ENET_HOST_ANY;
        address.port = PORT_ADDRESS;

        const int maxClients = Application::Configuration::NetworkConfiguration::GetMaxClients();
        host_ = enet_host_create(&address, maxClients, 2, 0, 0);
        if (!host_)
        {
            Module::LogError("EnetUDPNetworkSystem: ポート " + std::to_string(PORT_ADDRESS) + " で待ち受けられませんでした");
            state_ = ConnectionState::Failed;
            return;
        }

        playerId_ = PlayerId(nextPlayerId_++);
        state_ = ConnectionState::Connected;

        Packet packet = Packet::Create(DefaultPacketType::AssignPlayerId);
        packet.Data().Write(playerId_);
        receivedQueue_.push(packet);
    }

    void EnetUDPNetworkSystem::StartClient(const HostEndpoint& host)
    {
        host_ = enet_host_create(nullptr, 1, 2, 0, 0);
        if (!host_)
        {
            Module::LogError("EnetUDPNetworkSystem: クライアント用のソケットを作れませんでした");
            state_ = ConnectionState::Failed;
            return;
        }

        ENetAddress address{};
        if (enet_address_set_host(&address, host.address.c_str()) != 0)
        {
            Module::LogError("EnetUDPNetworkSystem: 接続先のアドレスを解決できませんでした: " + host.address);
            state_ = ConnectionState::Failed;
            return;
        }
        address.port = host.port;

        peer_ = enet_host_connect(host_, &address, 2, 0);
        if (!peer_)
        {
            state_ = ConnectionState::Failed;
            return;
        }
        enet_peer_timeout(peer_, 0, PEER_TIMEOUT_MIN_MS, PEER_TIMEOUT_MAX_MS);
    }

    EnetUDPNetworkSystem::~EnetUDPNetworkSystem()
    {
        if (host_)
        {
            // NOTE: ホスト側がタイムアウトを待たずに DISCONNECT を受け取れるよう、クライアントは切断を通知してから閉じる
            DisconnectGracefully(host_, peer_);
            enet_host_destroy(host_);
        }

        enet_deinitialize();
    }

    void EnetUDPNetworkSystem::Update()
    {
        if (!host_)
            return;

        unreliableThrottle_.Tick();

        ENetEvent event;

        while (enet_host_service(host_, &event, 0) > 0)
        {
            switch (event.type)
            {
            case ENET_EVENT_TYPE_CONNECT:
                {
                    if (mode_ == Mode::Server)
                    {
                        if (nextPlayerId_ > MAX_PLAYER_ID)
                        {
                            Module::LogError("EnetUDPNetworkSystem: PlayerId を使い切ったため接続を拒否しました");
                            enet_peer_disconnect_now(event.peer, 0);
                            break;
                        }

                        const PlayerId assignedId(nextPlayerId_++);
                        peers_[assignedId] = event.peer;
                        event.peer->data = EncodePeerData(assignedId);
                        enet_peer_timeout(event.peer, 0, PEER_TIMEOUT_MIN_MS, PEER_TIMEOUT_MAX_MS);

                        Packet p = Packet::Create(DefaultPacketType::AssignPlayerId);
                        p.Data().Write(assignedId);

                        SendToPeer(event.peer, p);

                        onConnectPlayer_.OnNext(assignedId);
                    }
                    break;
                }

            case ENET_EVENT_TYPE_RECEIVE:
                {
                    try
                    {
                        Packet p = PacketCodec::Decode(
                            event.packet->data,
                            event.packet->dataLength
                        );

                        Module::Network::LogPacket(Module::Network::PacketDirection::Receive, p.Type(), p.Delivery(), p.Data().Size());
                        receivedQueue_.push(p);
                    }
                    catch (const Module::Exception::PacketDeserializeException& exception)
                    {
                        // NOTE: ヘッダが不正な長さのパケットは捨てて受信ループを続ける
                        Module::LogWarning("EnetUDPNetworkSystem: 受信パケットを破棄しました: " + std::string(exception.what()));
                    }

                    enet_packet_destroy(event.packet);
                    break;
                }

            case ENET_EVENT_TYPE_DISCONNECT:
                {
                    // NOTE: event.data == 0 なら、相手が enet_peer_disconnect を呼ばずに消えたタイムアウト
                    const PlayerId leftId = DecodePeerData(event.peer->data);
                    Module::Log("Disconnect peer=" + leftId.ToString() + " data=" + std::to_string(event.data));

                    if (mode_ == Mode::Server)
                    {
                        peers_.erase(leftId);
                        NotifyPlayerLeft(leftId);
                    }
                    else if (event.peer == peer_)
                    {
                        // NOTE: 相手が居ない・満員などで PlayerId をもらう前に切れたなら接続失敗
                        state_ = state_ == ConnectionState::Connecting
                            ? ConnectionState::Failed
                            : ConnectionState::Disconnected;
                    }

                    event.peer->data = nullptr;
                    break;
                }

            default:
                break;
            }
        }

        instanceRegistry_.GetTickableRegistry().TickAll();
    }

    void EnetUDPNetworkSystem::Send(const Packet& packet)
    {
        if (!host_)
            return;

        const bool isUnreliable = packet.Delivery() == DeliveryMode::Unreliable;
        if (isUnreliable && !unreliableThrottle_.IsSendAllowed())
            return;

        Module::Network::LogPacket(Module::Network::PacketDirection::Send, packet.Type(), packet.Delivery(), packet.Data().Size());

        const ByteBuffer  buffer = PacketCodec::Encode(packet);
        const enet_uint32 flag   = isUnreliable ? 0 : ENET_PACKET_FLAG_RELIABLE;
        const enet_uint8  ch     = isUnreliable ? 1 : 0;

        ENetPacket* p = enet_packet_create(buffer.Data(), buffer.Size(), flag);

        if (mode_ == Mode::Server)
        {
            enet_host_broadcast(host_, ch, p);
            return;
        }

        // NOTE: ホスト喪失後や接続前の未接続のときは送らずに捨てる。enet_peer_send は失敗時にパケットを解放しない
        const bool sent = peer_ && peer_->state == ENET_PEER_STATE_CONNECTED && enet_peer_send(peer_, ch, p) == 0;
        if (!sent)
            enet_packet_destroy(p);
    }

    void EnetUDPNetworkSystem::SendTo(const PlayerId target, const Packet& packet)
    {
        const auto it = peers_.find(target);
        if (it != peers_.end())
            SendToPeer(it->second, packet);
    }

    void EnetUDPNetworkSystem::SendToPeer(ENetPeer* target, const Packet& packet)
    {
        if (!target)
            return;

        Module::Network::LogPacket(Module::Network::PacketDirection::Send, packet.Type(), packet.Delivery(), packet.Data().Size());

        const bool isUnreliable = packet.Delivery() == DeliveryMode::Unreliable;
        const ByteBuffer buffer = PacketCodec::Encode(packet);

        ENetPacket* p = enet_packet_create(
            buffer.Data(),
            buffer.Size(),
            isUnreliable ? 0 : ENET_PACKET_FLAG_RELIABLE
        );

        if (target->state != ENET_PEER_STATE_CONNECTED || enet_peer_send(target, isUnreliable ? 1 : 0, p) != 0)
            enet_packet_destroy(p);
    }

    void EnetUDPNetworkSystem::NotifyPlayerLeft(const PlayerId leftId)
    {
        if (leftId == PlayerId::Invalid())
            return;

        // NOTE: 離脱者の所有物はホストである自分が引き継ぐ。全クライアントへ配り、自分も同じディスパッチ経路で処理する
        Packet packet = Packet::Create(DefaultPacketType::PlayerLeft);
        packet.Data().Write(leftId);
        packet.Data().Write(playerId_);
        Send(packet);
        receivedQueue_.push(packet);
    }

    PlayerId EnetUDPNetworkSystem::GetPlayerId() const
    {
        return playerId_;
    }

    bool EnetUDPNetworkSystem::IsServer() const
    {
        return mode_ == Mode::Server;
    }

    void EnetUDPNetworkSystem::SetPlayerId(const PlayerId playerId)
    {
        playerId_ = playerId;
        if (state_ == ConnectionState::Connecting)
            state_ = ConnectionState::Connected;
    }

    ConnectionState EnetUDPNetworkSystem::GetConnectionState() const
    {
        return state_;
    }

    std::uint16_t EnetUDPNetworkSystem::ListenPort() const
    {
        return mode_ == Mode::Server && host_ ? host_->address.port : 0;
    }

    R4::Observable<PlayerId> EnetUDPNetworkSystem::OnConnectPlayer()
    {
        return onConnectPlayer_.AsObservable();
    }

    std::vector<Packet> EnetUDPNetworkSystem::PollPackets()
    {
        std::vector<Packet> result;
        result.reserve(receivedQueue_.size());

        while (!receivedQueue_.empty())
        {
            result.push_back(std::move(receivedQueue_.front()));
            receivedQueue_.pop();
        }

        return result;
    }

    INetworkObjectInstanceRegistry& EnetUDPNetworkSystem::GetInstanceRegistry()
    {
        return instanceRegistry_;
    }
}
