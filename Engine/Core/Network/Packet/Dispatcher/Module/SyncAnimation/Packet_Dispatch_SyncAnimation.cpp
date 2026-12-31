#include "Packet_Dispatch_SyncAnimation.h"

#include "Engine/Core/Network/Object/Registry/INetworkObjectInstanceRegistry.h"
#include "Engine/Module/AnimationTree/AnimationTree.h"
#include "Engine/Module/Component/Animator/Animator.h"
#include "Engine/Module/GameObject/ComponentGroup/ComponentGroup.h"
#include "Engine/Module/GameObject/Interface/IGameObject.h"

namespace NanamiEngine::Core::Network
{
    void SyncAnimationDispatcher::DispatchSendPacket(
        const NetworkObjectId id,
        const Module::AnimationTree::AnimationStateSnapshot& state)
    {
        Packet packet = Packet::Create(DefaultPacketType::SyncAnimation);
        packet.Data().Write(id);
        packet.Data().Write(state);
        packet.SetDelivery(DeliveryMode::Unreliable);
        SendPacket(packet);
    }

    void SyncAnimationDispatcher::OnReceive(const Packet& packet)
    {
        size_t offset = 0;
        const auto networkObjectId = packet.Data().Read<NetworkObjectId>(offset);

        // NOTE: 自分が所有者のオブジェクトは自分の送信のエコーなので無視する
        if (instanceRegistry_.OwnerOf(networkObjectId) == PlayerId())
            return;

        const auto state = packet.Data().Read<Module::AnimationTree::AnimationStateSnapshot>(offset);

        const auto gameObject = instanceRegistry_.Find(networkObjectId).lock();
        if (!gameObject)
            return;

        const auto animator = gameObject->Components().Catch<Module::Component::Animator>().lock();
        if (!animator)
            return;

        auto* tree = animator->GetAnimationTree();
        if (!tree)
            return;

        tree->ApplyRemoteState(state, animator->AnimationModelHandle());
    }
}
