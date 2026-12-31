#include "Rotator.h"

#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::Module::Component::Rotator::OnUpdate()
{
    if (!IsEnable())
        return;

    const float angleRad = glm::radians(rotateSpeedDegPerSec_) * NanamiEngine::Time::DeltaTime();
    Transform().Rotate(glm::angleAxis(angleRad, glm::normalize(rotateAxis_)));
}

void NanamiEngine::Module::Component::Rotator::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("rotateAxis_", rotateAxis_);
    LibCore::ImGuiHelper::OnDrawInputField("rotateSpeedDegPerSec_", rotateSpeedDegPerSec_);
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::Module::Component::Rotator);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::Module::LifeCycleCallback::IUpdatable, NanamiEngine::Module::Component::Rotator);
#pragma endregion
