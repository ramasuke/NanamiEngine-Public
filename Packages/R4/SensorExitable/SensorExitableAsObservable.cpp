#include "SensorExitableAsObservable.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

NanamiEngine::R4::Observable<std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>> NanamiEngine::R4::
SensorExitableAsObservable::OnAction() const
{
    return onAction_.AsObservable();
}

void NanamiEngine::R4::SensorExitableAsObservable::OnTriggerExit(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
{
    onAction_.OnNext(gameObject);
}

void NanamiEngine::R4::SensorExitableAsObservable::OnDrawGui()
{
    
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::R4::SensorExitableAsObservable);
#pragma endregion
