#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include "Engine/Module/Physics/ContactCallback/SensorStayable/Engine_Physics_ISensorStayable.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Packages/R4/R4.h"
#include "Engine/Module/Physics/ContactListener/ContactedData/Manifold/Engine_Physics_Manifold.h"

namespace NanamiEngine::R4
{
    struct NANAMI_API SensorStayContext final
    {
        Module::Physics::Manifold manifold_;
        std::shared_ptr<Module::GameObject::IGameObject> gameObject_;
    };

    class NANAMI_API SensorStayableAsObservable final : public Module::Component::ComponentBase,
                                             public Module::Physics::Callback::ISensorStayable
    {
    public:
        [[nodiscard]] R4::Observable<SensorStayContext> OnAction() const;

    private:
        void OnTriggerStay(const Module::Physics::Manifold& contactManifold,
                           const std::shared_ptr<Module::GameObject::IGameObject>& gameObject) override;

        R4::Subject<SensorStayContext> onAction_;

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

CEREAL_CLASS_VERSION(NanamiEngine::R4::SensorStayableAsObservable, 0);
