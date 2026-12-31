#include "ComponentBase.h"

NanamiEngine::Module::Component::ComponentBase:: ComponentBase() = default;

NanamiEngine::Module::Component::ComponentBase::~ComponentBase()
{
    // NOTE: ComponentGroup::OnDestroy を通らずに捨てられた場合の保険
    ImplementCancelOnDestroy();
}

void NanamiEngine::Module::Component::ComponentBase::InitComponent(
    const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& ownerGameObject)
{
    gameObjectRef_ = ownerGameObject;
}

void NanamiEngine::Module::Component::ComponentBase::OnDrawGui()
{
    
}

void NanamiEngine::Module::Component::ComponentBase::ImplementCancelOnDestroy()
{
    destroyCancellationTokenSource_.Cancel();
}

void NanamiEngine::Module::Component::ComponentBase::ResetGuid()
{
    guid_ = Guid();
}

void NanamiEngine::Module::Component::ComponentBase::SetEnable(const bool enable)
{
    isEnable_ = enable;
}

bool NanamiEngine::Module::Component::ComponentBase::IsEnable() const
{
    return isEnable_;
}
