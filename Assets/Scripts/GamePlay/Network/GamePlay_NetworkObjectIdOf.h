#pragma once
#include <Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h>

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace GamePlay::Network
{
    // NOTE: gameObject のネットワーク上の id。オンラインでない、またはネットワーク生成されていなければ Invalid
    NanamiEngine::Core::Network::NetworkObjectId NetworkObjectIdOf(NanamiEngine::Module::GameObject::IGameObject& gameObject);
}
