#pragma once
#define WIN32_LEAN_AND_MEAN
#include <unordered_map>
#include <vector>
#include "../glm/vec3.hpp"
#include "../../CustomPacketDispatcherBase.h"
#include "../../../Custom_PacketType.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "../../../../../Game/PlayerAvatar/Type/PlayerAvatarType.h"
#include "Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h"
#include "../../../../../../../Data/PlayerAvatar/Factory/PlayerAvatarFactory.h"
#include "../LibCore/cereal/glm/GlmHelper.h"
#include "Packages/R4/R4.h"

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
            Core::Network::DefaultPacketDispatcher& defaultDispatchers,
            const Core::Network::IPlayerIdProvider& playerIdProvider,
            Core::Network::IPacketSender& packetSender,
            Asset::PlayerAvatarFactory& playerAvatarFactory);
        ~SpawnPlayerDispatcher() override;

        [[nodiscard]] std::weak_ptr<IPlayerAvatar> DispatchSendPacket(
            PlayerAvatar::PlayerAvatarType type,
            glm::vec3 position,
            glm::quat rotation);

        void OnReceive(const Core::Network::Packet& packet) override;

        Asset::PlayerAvatarFactory& playerAvatarFactory_;

    private:
        // NOTE: ホストだけが持つ、後入りへ再送するスポーン履歴。ルートの NetworkObjectId が登録済みのものだけ再送する
        struct HistoryEntry
        {
            Core::Network::NetworkObjectId rootId;
            Core::Network::Packet          packet;
        };
        std::vector<HistoryEntry> spawnPacketHistory_;
        R4::Disposable newPlayerSubscription_;
        R4::Disposable playerLeftSubscription_;
        // NOTE: キー: PlayerId
        std::unordered_map<int8_t, Asset::PlayerAvatarAttachments> remoteAttachments_;
    };
}
