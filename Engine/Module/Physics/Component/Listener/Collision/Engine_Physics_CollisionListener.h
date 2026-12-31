#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <unordered_map>
#include <memory>

#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Module/Physics/ContactCallback/ICollisionEnterable/Engine_Physics_ICollisionEnterable.h"
#include "Engine/Module/Physics/ContactCallback/ICollisionExitable/Engine_Physics_ICollisionExitable.h"
#include "Engine/Module/Physics/ContactCallback/SensorEnterable/Engine_Physics_ISensorEnterable.h"
#include "Engine/Module/Physics/ContactCallback/SensorExitable/Engine_Physics_ISensorExitable.h"
#include "Packages/R4/R4.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API CollisionListener final : public ComponentBase,
                                    public Physics::Callback::ICollisionEnterable,
                                    public Physics::Callback::ICollisionExitable,
                                    public Physics::Callback::ISensorEnterable,
                                    public Physics::Callback::ISensorExitable
    {
    public:
        using GameObjectPtr = std::weak_ptr<GameObject::IGameObject>;
        using Container = std::unordered_map<Guid, GameObjectPtr, GuidHash>;
        using CollisionEnter = std::pair<const Physics::Manifold&, const std::shared_ptr<GameObject::IGameObject>&>;
        using CollisionExit  = const std::shared_ptr<GameObject::IGameObject>&;

        [[nodiscard]] R4::Observable<CollisionEnter> OnCollisionEnterAsObservable() const;  
        [[nodiscard]] R4::Observable<CollisionEnter> OnTriggerEnterAsObservable() const; 
        [[nodiscard]] const Container& GetCollisionEnterObjects() const;
        [[nodiscard]] const Container& GetCollisionStayObjects () const;
        [[nodiscard]] const Container& GetTriggerEnterObjects  () const;
        [[nodiscard]] const Container& GetTriggerStayObjects   () const;

    private:
        void OnCollisionEnter(const Physics::Manifold& maniFold,
            const std::shared_ptr<GameObject::IGameObject>& other) override;
        void OnCollisionExit(const std::shared_ptr<GameObject::IGameObject>& other) override;
        void OnTriggerEnter(const Physics::Manifold& contactManifold,
            const std::shared_ptr<GameObject::IGameObject>& gameObject) override;
        void OnTriggerExit(const std::shared_ptr<GameObject::IGameObject>& other) override;
        
        R4::Subject<CollisionEnter> onCollisionEnter_;
        R4::Subject<CollisionEnter> onTriggerEnter_;
        Container collisionEnterSet_;
        Container collisionStaySet_;
        Container triggerEnterSet_;
        Container triggerStaySet_;
        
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

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::CollisionListener, 0);
