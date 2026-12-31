#include "Engine_Network_NetworkComponent.h"

#include "Engine/Module/Network/Engine_Network_NetworkRunner.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Network
{
    void NetworkComponent::NetworkAwake(const Core::Network::NetworkObjectId id)
    {
        objectId_ = id;
        localIndex_ = 0;
        for (const auto& obj : networkObjects_)
            obj->NetworkAwake(id, localIndex_);
    }

    void NetworkComponent::NetworkedTick()
    {
        
    }

    bool NetworkComponent::HasStateAuthority() const
    {
        if (objectId_ == Core::Network::NetworkObjectId::Invalid())
            return false;

        return NetworkRunner().IsLocallyOwned(objectId_);
    }

    Core::Network::NetworkObjectId NetworkComponent::GetNetworkObjectId() const
    {
        return objectId_;
    }

    NetworkRunnerBase& NetworkComponent::NetworkRunner() const
    {
        return NetworkRunnerBase::Instance();
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace Network = NanamiEngine::Module::Network;
ENGINE_REGISTER_COMPONENT(Network::NetworkComponent);
#pragma endregion
