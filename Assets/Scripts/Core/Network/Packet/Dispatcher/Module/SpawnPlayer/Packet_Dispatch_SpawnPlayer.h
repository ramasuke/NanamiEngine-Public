#pragma once
#define WIN32_LEAN_AND_MEAN
#include <unordered_map>
#include <vector>
#include <glm/vec3.hpp>
#include "Scripts/Core/Network/Packet/Dispatcher/CustomPacketDispatcherBase.h"
#include "Scripts/Core/Network/Packet/Custom_PacketType.h"
#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/Core/Game/PlayerAvatar/Type/PlayerAvatarType.h"
#include <Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h>
#include "Data/PlayerAvatar/Factory/PlayerAvatarFactory.h"
#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <Packages/R4/R4.h>

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace NanamiEngine::Module::Asset
{
    class PrefabGameObjectFile;
}

namespace GameCore
{
    class IPlayerAvatar;
}

namespace GamePlay::PlayerAvatar::SwordMan
{
    class SwordManAvatar;
}

namespace GameCore::Network
{
    class SpawnPlayerDispatcher final : public CustomDispatcherBase
    {
    public:
        explicit SpawnPlayerDispatcher(
            NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
            const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
            NanamiEngine::Core::Network::IPacketSender& packetSender,
            NanamiEngine::Module::Asset::PlayerAvatarFactory& playerAvatarFactory);
        ~SpawnPlayerDispatcher() override;

        [[nodiscard]] std::weak_ptr<IPlayerAvatar> DispatchSendPacket(
            PlayerAvatar::PlayerAvatarType type,
            glm::vec3 position,
            glm::quat rotation);

        void OnReceive(const NanamiEngine::Core::Network::Packet& packet) override;

        NanamiEngine::Module::Asset::PlayerAvatarFactory& playerAvatarFactory_;

    private:
        // NOTE: ホストだけが持つ、後入りへ再送するスポーン履歴。ルートの NetworkObjectId が登録済みのものだけ再送する
        struct HistoryEntry
        {
            NanamiEngine::Core::Network::NetworkObjectId rootId;
            NanamiEngine::Core::Network::Packet          packet;
        };
        std::vector<HistoryEntry> spawnPacketHistory_;
        NanamiEngine::R4::Disposable newPlayerSubscription_;
        NanamiEngine::R4::Disposable playerLeftSubscription_;
        // NOTE: キー: PlayerId
        std::unordered_map<int8_t, NanamiEngine::Module::Asset::PlayerAvatarAttachments> remoteAttachments_;
    };
}
