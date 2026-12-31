#pragma once
#define WIN32_LEAN_AND_MEAN
#include <memory>
#include <vector>
#include <glm/vec3.hpp>
#include "Scripts/Core/Network/Packet/Dispatcher/CustomPacketDispatcherBase.h"
#include "Scripts/Core/Network/Packet/Custom_PacketType.h"
#include <Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h>
#include "Data/Enemy/Factory/EnemyFactory.h"
#include "Scripts/Core/Game/Npc/Enemy/Type/EnemyKind.h"
#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <Packages/R4/R4.h>

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace GameCore::Network
{
    class EnemySpawnDispatcher final : public CustomDispatcherBase
    {
    public:
        explicit EnemySpawnDispatcher(
            NanamiEngine::Core::Network::DefaultPacketDispatcher& defaultDispatchers,
            const NanamiEngine::Core::Network::IPlayerIdProvider& playerIdProvider,
            NanamiEngine::Core::Network::IPacketSender& packetSender,
            NanamiEngine::Module::Asset::EnemyFactory& enemyFactory);
        ~EnemySpawnDispatcher() override;

        // NOTE: prefab が nullptr なら kind の既定の prefab
        std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> DispatchSendPacket(
            Npc::Enemy::EnemyKind kind,
            const std::shared_ptr<NanamiEngine::Module::Asset::PrefabGameObjectFile>& prefab,
            glm::vec3 position,
            glm::quat rotation);

        void OnReceive(const NanamiEngine::Core::Network::Packet& packet) override;

    private:
        // NOTE: ホストだけが持つ、後入りへ再送するスポーン履歴。ルートの NetworkObjectId がまだ登録されているものだけ再送する
        struct HistoryEntry
        {
            NanamiEngine::Core::Network::NetworkObjectId rootId;
            NanamiEngine::Core::Network::Packet          packet;
        };
        std::vector<HistoryEntry> spawnPacketHistory_;
        NanamiEngine::R4::Disposable newPlayerSubscription_;
        NanamiEngine::Module::Asset::EnemyFactory& enemyFactory_;
    };
}
