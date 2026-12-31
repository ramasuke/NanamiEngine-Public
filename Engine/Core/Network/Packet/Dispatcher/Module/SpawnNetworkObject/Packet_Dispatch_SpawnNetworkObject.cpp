#include "Packet_Dispatch_SpawnNetworkObject.h"

#include <algorithm>
#include <cereal/types/vector.hpp>
#include "Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h"
#include "Engine/Core/Network/Engine_Network_INetworkSystem.h"
#include "Engine/Module/Scene/GameObject/Helper/GameObject.h"
#include "Engine/Module/GameObject/Interface/IGameObject.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Core/Network/Object/Awakable/INetworkAwakable.h"
#include "Engine/Core/Network/Object/Registry/INetworkObjectInstanceRegistry.h"
#include "Engine/Module/Network/Object/Component/GameObject/Engine_Network_NetworkGameObject.h"
#include "Engine/Core/Network/Object/PrefabRegistry/NetworkPrefabObjectRegistry.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"

namespace NanamiEngine::Core::Network
{
    SpawnNetworkObject::SpawnNetworkObject(
        const IPlayerIdProvider& playerIdProvider,
        IPacketSender& packetSender,
        INetworkObjectInstanceRegistry& instanceRegistry)
        : PacketDispatcherBase(playerIdProvider, packetSender)
        , instanceRegistry_(instanceRegistry)
    {
    }

    NetworkObjectId SpawnNetworkObject::CreateNetworkObjectId()
    {
        // NOTE: 上位バイトは採番の名前空間。各ピアが独立に採番しても衝突しないようにするためのもの
        const uint32_t namespaceBits = static_cast<uint8_t>(PlayerId().Value());
        const NetworkObjectId assignedId(namespaceBits << 16 | nextNetworkObjectId_++ & 0xFFFF);
        return assignedId;
    }

    bool SpawnNetworkObject::IsNetworkNode(const std::shared_ptr<Module::GameObject::IGameObject>& gameObject)
    {
        if (gameObject->Components().Catch<Module::Network::NetworkGameObject>().lock())
            return true;

        return !gameObject->Components().Catches<INetworkAwakable>().empty();
    }

    std::vector<std::shared_ptr<Module::GameObject::IGameObject>> SpawnNetworkObject::CollectNetworkGameObjects(
        const std::shared_ptr<Module::GameObject::IGameObject>& root) const
    {
        std::vector<std::shared_ptr<Module::GameObject::IGameObject>> nodes;

        if (IsNetworkNode(root))
            nodes.push_back(root);

        for (const auto& child : root->Transform().GetAllChildren())
            if (IsNetworkNode(child))
                nodes.push_back(child);

        return nodes;
    }

    void SpawnNetworkObject::ApplyNetworkIds(
        const std::vector<NetworkObjectId>& ids,
        const std::shared_ptr<Module::GameObject::IGameObject>& gameObject,
        const OwnerLeavePolicy policy,
        const struct PlayerId owner)
    {
        const auto nodes = CollectNetworkGameObjects(gameObject);
        if (nodes.size() != ids.size())
            Module::LogError("SpawnNetworkObject: NetworkGameObject の数(" + std::to_string(nodes.size()) +
                ")と受け取った NetworkObjectId の数(" + std::to_string(ids.size()) + ")が一致していません");

        const auto count = std::min(nodes.size(), ids.size());
        for (size_t i = 0; i < count; ++i)
        {
            instanceRegistry_.RegisterWithId(ids[i], nodes[i], policy, owner);

            // NOTE: NetworkGameObject が無いノードは INetworkAwakable へ直接 NetworkAwake する
            if (const auto networkGameObject = nodes[i]->Components().Catch<Module::Network::NetworkGameObject>().lock())
            {
                networkGameObject->SetNetworkObjectId(ids[i]);
                continue;
            }
            for (const auto& awakable : nodes[i]->Components().Catches<INetworkAwakable>())
                awakable.lock()->NetworkAwake(ids[i]);
        }
    }

    std::vector<NetworkObjectId> SpawnNetworkObject::AllocateIdsAndRegister(
        const std::shared_ptr<Module::GameObject::IGameObject>& gameObject,
        const OwnerLeavePolicy policy,
        const struct PlayerId owner)
    {
        const auto nodeCount = CollectNetworkGameObjects(gameObject).size();

        std::vector<NetworkObjectId> ids;
        ids.reserve(nodeCount);
        for (size_t i = 0; i < nodeCount; ++i)
            ids.push_back(CreateNetworkObjectId());

        ApplyNetworkIds(ids, gameObject, policy, owner);
        return ids;
    }

    void SpawnNetworkObject::RegisterWithNetworkIds(
        const std::vector<NetworkObjectId>& ids,
        const std::shared_ptr<Module::GameObject::IGameObject>& gameObject,
        const OwnerLeavePolicy policy,
        const struct PlayerId owner)
    {
        ApplyNetworkIds(ids, gameObject, policy, owner);
    }

    void SpawnNetworkObject::DespawnAndUnregister(const std::shared_ptr<Module::GameObject::IGameObject>& root)
    {
        if (!root)
            return;

        for (const auto& node : CollectNetworkGameObjects(root))
            instanceRegistry_.UnregisterObject(node);

        // NOTE: 破棄は削除キュー経由で、子オブジェクトも一緒に破棄される
        root->OnDestroy();
    }

    std::shared_ptr<Module::GameObject::IGameObject> SpawnNetworkObject::SpawnAndRegister(
        Module::Asset::PrefabGameObjectFile& prefabFile,
        const glm::vec3 position,
        const glm::quat rotation)
    {
        const auto gameObject = Scene::GameObject::Instantiate(prefabFile, position, rotation).lock();
        if (gameObject)
            AllocateIdsAndRegister(gameObject, OwnerLeavePolicy::Transfer, PlayerId());
        return gameObject;
    }

    std::shared_ptr<Module::GameObject::IGameObject> SpawnNetworkObject::DispatchSendPacket(
        Module::Asset::PrefabGameObjectFile& prefabFile,
        const glm::vec3 position,
        const glm::quat rotation)
    {
        // NOTE: .prefab の読み込みに失敗している場合は Content() が null
        const auto prefabContent = prefabFile.Content();
        if (!prefabContent)
        {
            Module::LogError("SpawnNetworkObject: Prefab の内容が読み込まれていないため Spawn できません: " + prefabFile.GetContentPath());
            return nullptr;
        }

        const auto gameObject = Scene::GameObject::Instantiate(prefabFile, position, rotation).lock();
        if (!gameObject)
            return nullptr;

        const auto assignedIds = AllocateIdsAndRegister(gameObject, OwnerLeavePolicy::Transfer, PlayerId());

        Packet packet = Packet::Create(DefaultPacketType::SpawnNetworkObject);
        packet.Data().Write(PlayerId()); // 送信者 兼 初期所有者
        packet.Data().Write(prefabContent->GetGuid());
        packet.Data().Write(position);
        packet.Data().Write(rotation);
        packet.Data().Write(assignedIds);

        SendPacket(packet);
        return gameObject;
    }

    void SpawnNetworkObject::OnReceive(const Packet& packet)
    {
        size_t offset = 0;
        const auto playerId         = packet.Data().Read<struct PlayerId>(offset);
        const auto spawnObjectGuid  = packet.Data().Read<Guid>(offset);
        const auto position         = packet.Data().Read<glm::vec3>(offset);
        const auto rotation         = packet.Data().Read<glm::quat>(offset);
        const auto networkObjectIds = packet.Data().Read<std::vector<NetworkObjectId>>(offset);

        if (playerId == PlayerId())
            return;

        const auto spawnObject = NetworkObjectRegistry().Catch(spawnObjectGuid);
        if (spawnObject.expired())
            return;

        const auto gameObject = Scene::GameObject::Instantiate(*spawnObject.lock(), position, rotation).lock();
        if (gameObject)
            ApplyNetworkIds(networkObjectIds, gameObject, OwnerLeavePolicy::Transfer, playerId);
    }
}
