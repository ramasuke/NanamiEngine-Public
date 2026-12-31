#include "Packet_Dispatch_SpawnPlayer.h"

#include <cereal/types/vector.hpp>
#include <Engine/Core/Network/Packet/Dispatcher/Packet_PacketDispatcherGroup.h>
#include "Data/PlayerAvatar/Factory/PlayerAvatarFactory.h"
#include "Scripts/GamePlay/PlayerAvatar/SwordMan/SwordManAvatar.h"
#include "Scripts/Core/Game/PlayerAvatar/Status/NullPlayerAvatarStatus.h"

namespace GameCore::Network
{
    SpawnPlayerDispatcher::SpawnPlayerDispatcher(
        NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
        const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
        NanamiEngine::Core::Network::IPacketSender& packetSender,
        NanamiEngine::Module::Asset::PlayerAvatarFactory& playerAvatarFactory)
            : CustomDispatcherBase(defaultDispatchers, playerIdProvider, packetSender)
            , playerAvatarFactory_(playerAvatarFactory)
    {
        // NOTE: 通知はホストにしか来ないうえ、中継経由ではホストかどうかが接続後に決まるので IsServer() で絞らない
        newPlayerSubscription_ = PacketSender().OnConnectPlayer().Subscribe(
            [this](const NanamiEngine::Core::Network::PlayerId joined)
            {
                // NOTE: 離脱して既に破棄されたアバターの履歴は再送せずに捨てる
                for (auto it = spawnPacketHistory_.begin(); it != spawnPacketHistory_.end();)
                {
                    if (DefaultDispatch().FindNetworkObject(it->rootId).lock())
                    {
                        PacketSender().SendTo(joined, it->packet);
                        ++it;
                    }
                    else
                    {
                        it = spawnPacketHistory_.erase(it);
                    }
                }
            });

        // NOTE: 離脱者のアバター本体は SessionDispatcher が破棄済み。ここでは付属のステータスUI等を片付ける
        playerLeftSubscription_ = DefaultDispatch().Session().OnPlayerLeft().Subscribe(
            [this](const NanamiEngine::Core::Network::PlayerId left)
            {
                const auto it = remoteAttachments_.find(left.Value());
                if (it == remoteAttachments_.end())
                    return;
                playerAvatarFactory_.DestroyAttachments(it->second);
                remoteAttachments_.erase(it);
            });
    }

    SpawnPlayerDispatcher::~SpawnPlayerDispatcher()
    {
        newPlayerSubscription_.Dispose();
        playerLeftSubscription_.Dispose();
    }

    std::weak_ptr<IPlayerAvatar>
    SpawnPlayerDispatcher::DispatchSendPacket(
        const PlayerAvatar::PlayerAvatarType type,
        const glm::vec3 position,
        const glm::quat rotation)
    {
        auto playerAvatar = playerAvatarFactory_.LoadInitedPlayerAvatar(
            type, position, nullptr, true, std::make_shared<PlayerAvatar::NullPlayerAvatarStatus>());
        auto gameObject = playerAvatar->PlayerTransform().GetGameObject();

        gameObject->Transform().SetWorldRot(rotation);
        const auto networkObjectIds = DefaultDispatch().Spawn().AllocateIdsAndRegister(gameObject, NanamiEngine::Core::Network::OwnerLeavePolicy::Destroy, PlayerId());

        NanamiEngine::Core::Network::Packet packet = NanamiEngine::Core::Network::Packet::Create(static_cast<NanamiEngine::Core::Network::PacketType>(EPacketType::SpawnPlayerAvatar));
        packet.Data().Write(PlayerId()); // 送信者 兼 初期所有者
        packet.Data().Write(static_cast<int>(type));
        packet.Data().Write(position);
        packet.Data().Write(rotation);
        packet.Data().Write(networkObjectIds);

        // NOTE: cereal のポリモーフィック書き込み用に、所有権を持たない shared_ptr で包む
        GameCore::PlayerAvatar::IPlayerAvatarStatus* statusPtr = &playerAvatar->PlayerStatus();
        auto statusNoopDeleter = [](GameCore::PlayerAvatar::IPlayerAvatarStatus*) {};
        const std::shared_ptr<GameCore::PlayerAvatar::IPlayerAvatarStatus> status(statusPtr, statusNoopDeleter);
        packet.Data().Write(status);

        if (IsServer() && !networkObjectIds.empty())
            spawnPacketHistory_.push_back({ networkObjectIds.front(), packet });
        
        SendPacket(packet);

        return playerAvatar;
    }

    void SpawnPlayerDispatcher::OnReceive(const NanamiEngine::Core::Network::Packet& packet)
    {
        size_t readOffset = 0;
        const auto playerId        = packet.Data().Read<NanamiEngine::Core::Network::PlayerId>(readOffset);
        const auto avatarTypeInt   = packet.Data().Read<int>(readOffset);
        const auto position        = packet.Data().Read<glm::vec3>(readOffset);
        const auto rotation        = packet.Data().Read<glm::quat>(readOffset);
        const auto networkObjectIds = packet.Data().Read<std::vector<NanamiEngine::Core::Network::NetworkObjectId>>(readOffset);
        const auto status           = packet.Data().Read<std::shared_ptr<GameCore::PlayerAvatar::IPlayerAvatarStatus>>(readOffset);

        if (playerId == NanamiEngine::Core::Network::PlayerId())
            return;

        if (IsServer() && !networkObjectIds.empty())
            spawnPacketHistory_.push_back({ networkObjectIds.front(), packet });

        const auto type = static_cast<PlayerAvatar::PlayerAvatarType>(avatarTypeInt);
        auto loaded = playerAvatarFactory_.LoadInitedPlayerAvatarWithAttachments(type, position, nullptr, false, status);
        auto playerAvatar = loaded.avatar;
        remoteAttachments_[playerId.Value()] = loaded.attachments;
        auto gameObject = playerAvatar->PlayerTransform().GetGameObject();

        gameObject->Transform().SetWorldRot(rotation);
        DefaultDispatch().Spawn().RegisterWithNetworkIds(networkObjectIds, gameObject, NanamiEngine::Core::Network::OwnerLeavePolicy::Destroy, playerId);
    }
}
