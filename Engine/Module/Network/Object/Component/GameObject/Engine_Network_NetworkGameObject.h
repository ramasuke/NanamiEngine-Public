#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Core/Network/Object/INetworkObject.h"
#include "Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h"
#include "Engine/Module/Component/ComponentBase.h"

namespace NanamiEngine::Module::Network
{
    // NOTE: ネットワーク上で同じオブジェクトとして扱うための ID を持たせるコンポーネント
    class NANAMI_API NetworkGameObject final : public Component::ComponentBase,
                                    public Core::Network::INetworkObject
    {
    public:
        [[nodiscard]] Core::Network::NetworkObjectId GetNetworkObjectId() const { return networkObjectId_; }
        void SetNetworkObjectId(Core::Network::NetworkObjectId id);

    private:
        void InitNetworkObject() const;
        
        Core::Network::NetworkObjectId networkObjectId_ = Core::Network::NetworkObjectId::Invalid();

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
        }
#pragma endregion
    };
}
CEREAL_CLASS_VERSION(NanamiEngine::Module::Network::NetworkGameObject, 0);
