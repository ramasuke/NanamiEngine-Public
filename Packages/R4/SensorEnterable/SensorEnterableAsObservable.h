#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Physics/ContactCallback/SensorEnterable/Engine_Physics_ISensorEnterable.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Packages/R4/R4.h"
#include "Engine/Module/Physics/ContactListener/ContactedData/Manifold/Engine_Physics_Manifold.h"

namespace NanamiEngine::R4
{
    struct NANAMI_API SensorEnterContext final
    {
        Module::Physics::Manifold manifold_;
        std::shared_ptr<Module::GameObject::IGameObject> gameObject_;
    };
    
    class NANAMI_API SensorEnterableAsObservable final : public Module::Component::ComponentBase,
                                              public Module::Physics::Callback::ISensorEnterable
    {
    public:
        [[nodiscard]] R4::Observable<SensorEnterContext> OnAction() const;

    private:
        void OnTriggerEnter(const Module::Physics::Manifold& contactManifold,
                            const std::shared_ptr<Module::GameObject::IGameObject>& gameObject) override;

        R4::Subject<SensorEnterContext> onAction_;
        
#pragma region Serialization Function
    public:
        void OnDrawGui() {
        }

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<Module::Physics::Callback::ISensorEnterable>(this));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            archive(cereal::base_class<Module::Physics::Callback::ISensorEnterable>(this));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::R4::SensorEnterableAsObservable, 0);
