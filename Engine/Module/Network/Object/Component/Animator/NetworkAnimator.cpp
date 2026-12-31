#include "NetworkAnimator.h"

#include "Engine/Module/Network/Engine_Network_NetworkRunner.h"
#include "Engine/Module/Network/Object/Component/GameObject/Engine_Network_NetworkGameObject.h"
#include "Engine/Module/Component/Animator/Animator.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Network
{
    void NetworkAnimator::NetworkedTick()
    {
        if (!HasStateAuthority())
            return;

        // NOTE: NetworkComponent だけで NetworkGameObject を持たない子ノードでも落ちないよう、自身の ID を使う
        const auto id = GetNetworkObjectId();

        const auto animator = Components().Catch<Component::Animator>().lock();
        if (!animator)
            return;

        auto* tree = animator->GetAnimationTree();
        if (!tree)
            return;

        const auto state = tree->GetCurrentState();

        NetworkRunner().DefaultDispatcher()
            .SyncAnimation().DispatchSendPacket(id, state);
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace Network = NanamiEngine::Module::Network;
NANAMI_REGISTER_TYPE(Network::NetworkAnimator, NanamiEngine::Module::Network::NetworkComponent);
#pragma endregion
