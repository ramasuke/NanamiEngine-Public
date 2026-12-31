#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Network/Packet/Dispatcher/Packet_Dispatch_PacketDispatcherBase.h"
#include "Engine/Core/Network/PlayerId/PlayerId.h"
#include "Packages/R4/R4.h"

namespace NanamiEngine::Core::Network
{
    class INetworkSystem;
    class INetworkObjectInstanceRegistry;
    class SyncTransformDispatcher;
}

namespace NanamiEngine::Core::Network
{
    // NOTE: 離脱した参加者の所有物の引き継ぎと、新規参加者への所有者テーブルの配布
    class NANAMI_API SessionDispatcher final : public PacketDispatcherBase
    {
    public:
        explicit SessionDispatcher(
            INetworkSystem& networkSystem,
            INetworkObjectInstanceRegistry& instanceRegistry,
            SyncTransformDispatcher& syncTransform);
        ~SessionDispatcher() override;

        void ReceivePacket(const Packet& packet) override;

        // NOTE: 離脱した PlayerId を通知する
        [[nodiscard]] R4::Observable<struct PlayerId> OnPlayerLeft() const { return onPlayerLeft_.AsObservable(); }

    private:
        void OnPlayerLeftReceived(const Packet& packet);
        void OnOwnershipSnapshotReceived(const Packet& packet);
        void ApplyPlayerLeft(struct PlayerId left, struct PlayerId newOwner);
        void SendOwnershipSnapshotTo(struct PlayerId target) const;

        INetworkSystem& networkSystem_;
        INetworkObjectInstanceRegistry& instanceRegistry_;
        SyncTransformDispatcher& syncTransform_;
        R4::Subject<struct PlayerId> onPlayerLeft_;
        R4::Disposable newPeerSubscription_;
    };
}
