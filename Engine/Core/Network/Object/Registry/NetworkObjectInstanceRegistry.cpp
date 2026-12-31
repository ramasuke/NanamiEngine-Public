#include "NetworkObjectInstanceRegistry.h"

#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Module/GameObject/Interface/IGameObject.h"
#include "Engine/Module/GameObject/ComponentGroup/ComponentGroup.h"
#include "Engine/Core/Network/Object/Tickable/INetworkTickable.h"

namespace NanamiEngine::Core::Network
{
    void NetworkObjectInstanceRegistry::RegisterWithId(
        const NetworkObjectId id,
        const std::weak_ptr<Module::GameObject::IGameObject>& object,
        const OwnerLeavePolicy policy,
        const PlayerId owner)
    {
        Entry& entry   = entries_[id.AsPrimitive()];
        entry.instance = object;
        entry.policy   = policy;
        // NOTE: 所有者が既に入っているのは OwnershipSnapshot が先に届いた移譲済みオブジェクト。巻き戻さない
        if (entry.owner == PlayerId::Invalid())
            entry.owner = owner;

        RegisterTickables(object);
    }

    void NetworkObjectInstanceRegistry::Unregister(const NetworkObjectId id)
    {
        entries_.erase(id.AsPrimitive());
    }

    void NetworkObjectInstanceRegistry::UnregisterObject(const std::shared_ptr<Module::GameObject::IGameObject>& object)
    {
        for (auto it = entries_.begin(); it != entries_.end();)
        {
            if (it->second.instance.lock() == object)
                it = entries_.erase(it);
            else
                ++it;
        }
    }

    std::weak_ptr<Module::GameObject::IGameObject> NetworkObjectInstanceRegistry::Find(
        const NetworkObjectId id) const
    {
        const auto it = entries_.find(id.AsPrimitive());
        if (it == entries_.end())
            return {};
        return it->second.instance;
    }

    PlayerId NetworkObjectInstanceRegistry::OwnerOf(const NetworkObjectId id) const
    {
        const auto it = entries_.find(id.AsPrimitive());
        if (it == entries_.end())
            return PlayerId::Invalid();
        return it->second.owner;
    }

    void NetworkObjectInstanceRegistry::SetOwner(const NetworkObjectId id, const PlayerId owner)
    {
        entries_[id.AsPrimitive()].owner = owner;
    }

    std::vector<OwnedEntry> NetworkObjectInstanceRegistry::CollectOwnedBy(const PlayerId owner) const
    {
        std::vector<OwnedEntry> result;
        for (const auto& [rawId, entry] : entries_)
        {
            if (entry.owner == owner && !entry.instance.expired())
                result.push_back({ NetworkObjectId(rawId), entry.policy });
        }
        return result;
    }

    std::vector<ObjectOwner> NetworkObjectInstanceRegistry::CollectOwners() const
    {
        std::vector<ObjectOwner> result;
        for (const auto& [rawId, entry] : entries_)
        {
            if (!entry.instance.expired())
                result.push_back({ NetworkObjectId(rawId), entry.owner });
        }
        return result;
    }

    void NetworkObjectInstanceRegistry::RegisterTickables(
        const std::weak_ptr<Module::GameObject::IGameObject>& weakObject)
    {
        const auto gameObject = weakObject.lock();
        if (!gameObject)
            return;

        for (const auto& tickable : gameObject->Components().Catches<INetworkTickable>())
            tickableRegistry_.Register(tickable);
    }
}
