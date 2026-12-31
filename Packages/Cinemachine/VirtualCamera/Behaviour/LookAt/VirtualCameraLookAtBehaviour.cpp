#include "VirtualCameraLookAtBehaviour.h"

#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/IVirtualCameraTarget.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour::SetTarget(
    const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& target)
{
    target_ = target;
}

void NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour::SetOffsetPos(const glm::vec3 lookAtTargetOffset)
{
    lookAtTargetOffset_ = lookAtTargetOffset;
}

void NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour::OnAwake()
{
    
}

void NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour::OnCameraUpdate()
{
    LookAtTarget();
}

void NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour::OnDebugRender()
{
    if (!NanamiEngine::Core::Application::ApplicationBase::GameWindow()->IsPlayMode())
    {
        LookAtTarget();
    }
}

void NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour::LookAtTarget() const
{
    if (!target_)
        return;
        
    const glm::vec3 cameraPos = Transform().GetWorldPos();
    const glm::vec3 targetPos = IVirtualCameraTarget::PositionOf(*target_.get()) + lookAtTargetOffset_;

    constexpr auto up = glm::vec3(0, 1, 0);

    glm::vec3 toTarget = targetPos - cameraPos;
    // NOTE: カメラと注視対象の座標が一致する場合、normalize(0,0,0)はNaNになるためフォールバック
    if (glm::dot(toTarget, toTarget) < 0.0001f)
        toTarget = glm::vec3(0.0f, 0.0f, 1.0f);
    const glm::vec3 forward = glm::normalize(toTarget);

    glm::vec3 rightAxis = glm::cross(up, forward);
    // NOTE: forwardがワールドupと平行な場合、crossがゼロベクトルになるため別軸でフォールバック
    if (glm::dot(rightAxis, rightAxis) < 0.0001f)
        rightAxis = glm::cross(glm::vec3(0, 0, 1), forward);
    const glm::vec3 right = glm::normalize(rightAxis);
    const glm::vec3 correctedUp = glm::cross(forward, right);

    glm::mat3 lookAtMatrix;
    lookAtMatrix[0] = right;
    lookAtMatrix[1] = correctedUp;
    lookAtMatrix[2] = forward;

    const glm::quat lookAtRotation = glm::normalize(glm::quat_cast(lookAtMatrix));
    Transform().SetWorldRot(lookAtRotation);
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::Module::LifeCycleCallback::IAwakable, NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::CineMachine::IVirtualCameraBehaviour, NanamiEngine::CineMachine::Behaviour::VirtualCameraLookAtBehaviour);
#pragma endregion
