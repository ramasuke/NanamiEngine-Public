#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <memory>
#include <type_traits>
#include <vector>

#include "Engine/Core/Network/Object/Awakable/INetworkAwakable.h"
#include "Engine/Core/Network/Object/Tickable/INetworkTickable.h"
#include "Engine/Core/Network/Object/SyncParameter/Network_SyncParameter.h"
#include "Engine/Core/Network/ObjectId/Engine_Network_NetworkObjectId.h"
#include "Engine/Module/Component/ComponentBase.h"

namespace NanamiEngine::Module::Network
{
    class NetworkRunnerBase;

    // NOTE: ネットワークで同期する処理を持つコンポーネントの基底
    class NANAMI_API NetworkComponent : public Component::ComponentBase,
                             public Core::Network::INetworkAwakable,
                             public Core::Network::INetworkTickable
    {
    public:
        
    protected:
        virtual void NetworkAwake(Core::Network::NetworkObjectId id) override;
        virtual void NetworkedTick() override;
        
        template<typename T>
        using SyncParam = std::shared_ptr<Core::Network::SyncParameter<T>>;
        
        template <typename T>
        SyncParam<T> CreateSyncParameter(T defaultValue = T())
        {
            auto ptr = std::make_shared<Core::Network::SyncParameter<T>>(std::move(defaultValue));
            networkObjects_.push_back(ptr);
            return ptr;
        }

        template <typename T, typename... Args>
        std::shared_ptr<T> CreateSyncObject(Args&&... args)
        {
            static_assert(std::is_base_of_v<Core::Network::NetworkObjectBase, T>,
                          "T must inherit from NetworkObjectBase");
            auto ptr = std::make_shared<T>(std::forward<Args>(args)...);
            networkObjects_.push_back(ptr);
            return ptr;
        }

        template <typename T>
        void RegisterSyncParameter(const std::shared_ptr<Core::Network::SyncParameter<T>>& param)
        {
            networkObjects_.push_back(param);
        }

        template <typename T>
        void RegisterSyncObject(const std::shared_ptr<T>& obj)
        {
            static_assert(std::is_base_of_v<Core::Network::NetworkObjectBase, T>,
                          "T must inherit from NetworkObjectBase");
            networkObjects_.push_back(obj);
        }

        // NOTE: 自分が生成したオブジェクトか
        [[nodiscard]] bool HasStateAuthority() const;
        [[nodiscard]] Core::Network::NetworkObjectId GetNetworkObjectId() const;
        [[nodiscard]] NetworkRunnerBase& NetworkRunner() const;

    private:
        Core::Network::NetworkObjectId objectId_;
        uint32_t localIndex_ = 0;
        std::vector<std::shared_ptr<Core::Network::NetworkObjectBase>> networkObjects_;
        

#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<Component::ComponentBase>(this));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<Component::ComponentBase>(this));
        }
#pragma endregion
    };
}
CEREAL_CLASS_VERSION(NanamiEngine::Module::Network::NetworkComponent, 0);
