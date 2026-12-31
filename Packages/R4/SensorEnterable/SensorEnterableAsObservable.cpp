#include "SensorEnterableAsObservable.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::R4::SensorEnterableAsObservable::OnTriggerEnter(
    const NanamiEngine::Module::Physics::Manifold& contactManifold,
    const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
{
    onAction_.OnNext(SensorEnterContext(contactManifold, gameObject));
}

NanamiEngine::R4::Observable<NanamiEngine::R4::SensorEnterContext> NanamiEngine::R4::SensorEnterableAsObservable::OnAction() const
{
    return onAction_.AsObservable();
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::R4::SensorEnterableAsObservable);
#pragma endregion
