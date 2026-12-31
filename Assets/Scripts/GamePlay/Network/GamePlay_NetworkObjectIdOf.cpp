#include "GamePlay_NetworkObjectIdOf.h"

#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/Network/Engine_Network_NetworkRunner.h>
#include <Engine/Module/Network/Object/Component/GameObject/Engine_Network_NetworkGameObject.h>

namespace GamePlay::Network
{
    NanamiEngine::Core::Network::NetworkObjectId NetworkObjectIdOf(NanamiEngine::Module::GameObject::IGameObject& gameObject)
    {
        if (!NanamiEngine::Module::Network::NetworkRunnerBase::TryGetInstance())
            return NanamiEngine::Core::Network::NetworkObjectId::Invalid();

        const auto networkGameObject = gameObject.Components().Catch<NanamiEngine::Module::Network::NetworkGameObject>().lock();
        return networkGameObject ? networkGameObject->GetNetworkObjectId() : NanamiEngine::Core::Network::NetworkObjectId::Invalid();
    }
}
