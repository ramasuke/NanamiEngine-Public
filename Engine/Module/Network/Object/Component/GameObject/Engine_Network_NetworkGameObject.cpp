#include "Engine_Network_NetworkGameObject.h"

#include "Engine/Module/Network/Engine_Network_NetworkRunner.h"
#include "Engine/Core/Network/Object/Awakable/INetworkAwakable.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Network
{
    void NetworkGameObject::SetNetworkObjectId(const Core::Network::NetworkObjectId id)
    {
        networkObjectId_ = id;
        InitNetworkObject();
    }

    void NetworkGameObject::InitNetworkObject() const
    {
        for (auto& awakable : Components().Catches<Core::Network::INetworkAwakable>())
        {
            awakable.lock()->NetworkAwake(networkObjectId_);
        }
    }

    void NetworkGameObject::OnDrawGui()
    {
        ImGui::Text(networkObjectId_.ToString().c_str());
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace Network = NanamiEngine::Module::Network;
ENGINE_REGISTER_COMPONENT(Network::NetworkGameObject);
#pragma endregion
