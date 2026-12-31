#include "CineMachineVirtualCamera.h"

#include <algorithm>

#include "Engine/Core/Application/Configuration/DebugDraw/ApplicationConfiguration_DebugDraw.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Packages/Cinemachine/Brain/CinemachineCameraBrain.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/Follow/VirtualCameraFollowBehaviour.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/LockOn/LockOnCameraBehaviour.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/LookAt/VirtualCameraLookAtBehaviour.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/Noise/NoiseCameraBehaviour.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/Shake/ShakeCameraBehaviour.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/ThirdPerson/ThirdPersonCameraBehaviour.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

void NanamiEngine::CineMachine::CineMachineVirtualCamera::SetPriority(const int priority)
{
    priority_.Value(priority);
}

float NanamiEngine::CineMachine::CineMachineVirtualCamera::Fov() const
{
    if (overrideFov_)
        return fov_;

    const auto* brain = CinemachineCameraBrain::Instance();
    return brain ? brain->DefaultFov() : SAMPLE_CAMERA_FOV;
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::UpdateBehaviours() const
{
    for (const auto& cameraBehaviour : cameraBehaviours_)
    {
        if (const auto behaviour = cameraBehaviour.lock())
            behaviour->OnCameraUpdate();
    }
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::MainCameraCallback() const
{
    for (const auto& cameraBehaviour : cameraBehaviours_)
    {
        cameraBehaviour.lock()->MainCameraCallback();
    }
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::OnBecameLive() const
{
    for (const auto& cameraBehaviour : cameraBehaviours_)
    {
        cameraBehaviour.lock()->OnBecameLive();
    }
}

std::optional<NanamiEngine::CineMachine::BlendIn> NanamiEngine::CineMachine::CineMachineVirtualCamera::CustomBlendIn() const
{
    if (!overrideBlendIn_)
        return std::nullopt;
    return BlendIn{ blendIn_secs_, blendInEase_ };
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::SetBlendIn(const float duration_secs, const LibCore::EaseType ease)
{
    overrideBlendIn_ = true;
    blendIn_secs_    = duration_secs;
    blendInEase_     = ease;
}

bool NanamiEngine::CineMachine::CineMachineVirtualCamera::WantsImmediateApply() const
{
    if (isImmediateApply_)
        return true;

    for (const auto& cameraBehaviour : cameraBehaviours_)
    {
        if (cameraBehaviour.lock()->WantsImmediateApply())
            return true;
    }
    return false;
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::OnAwake()
{
    CinemachineCameraBrain::SubscribeVirtualCamera(Components().Catch<CineMachineVirtualCamera>());
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::OnStart()
{
    // NOTE: Behaviour が OnAwake で RequireComponent した分も拾えるよう、全員の Awake 後に集める
    cameraBehaviours_ = Components().Catches<IVirtualCameraBehaviour>();
    std::ranges::stable_sort(cameraBehaviours_, {}, [](const std::weak_ptr<IVirtualCameraBehaviour>& behaviour)
    {
        const auto locked = behaviour.lock();
        return locked ? locked->Stage() : VirtualCameraStage::Aim;
    });
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::OnDestroy()
{
    CinemachineCameraBrain::UnSubscribeVirtualCamera(Components().Catch<CineMachineVirtualCamera>());
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("priority_", priority_);
    LibCore::ImGuiHelper::OnDrawInputField("overrideFov_", overrideFov_);
    if (overrideFov_)
        LibCore::ImGuiHelper::OnDrawInputField("fov_", fov_);
    LibCore::ImGuiHelper::OnDrawInputField("isImmediateApply_", isImmediateApply_);
    LibCore::ImGuiHelper::OnDrawInputField("overrideBlendIn_", overrideBlendIn_);
    if (overrideBlendIn_)
    {
        LibCore::ImGuiHelper::OnDrawInputField("blendIn_secs_", blendIn_secs_);
        static constexpr const char* EASE_NAMES[] = {
            "Linear", "OutQuad", "InQuad", "InOutQuad", "OutBack", "InBack",
            "InOutSine", "OutCubic", "InCubic", "InOutCubic", "SmoothStep" };
        int ease = static_cast<int>(blendInEase_);
        if (ImGui::Combo("blendInEase_", &ease, EASE_NAMES, IM_ARRAYSIZE(EASE_NAMES)))
            blendInEase_ = static_cast<LibCore::EaseType>(ease);
    }

    if (ImGui::Button("AddCameraBehaviour"))
    {
        ImGui::OpenPopup("AddCameraBehaviourPopup");
    }

    if (ImGui::BeginPopup("AddCameraBehaviourPopup"))
    {
        ImGui::Text("Virtual Camera Behaviour");
        ImGui::Separator();

        if (ImGui::Button("Add Follow"     )) Components().Add<Behaviour::VirtualCameraFollowBehaviour>();
        if (ImGui::Button("Add LookAt"     )) Components().Add<Behaviour::VirtualCameraLookAtBehaviour>();
        if (ImGui::Button("Add ThirdPerson")) Components().Add<Behaviour::ThirdPersonCameraBehaviour  >();
        if (ImGui::Button("Add LockOn"     )) Components().Add<Behaviour::LockOnCameraBehaviour       >();
        if (ImGui::Button("Add Shake"      )) Components().Add<Behaviour::ShakeCameraBehaviour        >();
        if (ImGui::Button("Add Noise"      )) Components().Add<Behaviour::NoiseCameraBehaviour        >();
        ImGui::EndPopup();
    }

    if (ImGui::Button("Move EditorCamera Here"))
    {
        const auto gameWindow = NanamiEngine::Core::Application::ApplicationBase::GameWindow();
        gameWindow->SetCameraPosition(Transform().GetWorldPos());
        gameWindow->SetCameraRotation(Transform().GetWorldRot());
    }
}

void NanamiEngine::CineMachine::CineMachineVirtualCamera::OnDebugRender()
{
    if (!NanamiEngine::Core::Application::Configuration::DebugDrawConfiguration::ShouldDrawVirtualCameraFrustum())
        return;

    const glm::vec3 eye     = Transform().GetWorldPos();
    const glm::vec3 forward = Transform().GetWorldRot() * glm::vec3(0, 0, 1);
    constexpr auto worldUp = glm::vec3(0, 1, 0);

    glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));
    glm::vec3 up    = glm::normalize(glm::cross(right, forward));

    int screenWidth, screenHeight;
    GetScreenState(&screenWidth, &screenHeight, nullptr);
    const float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);

    const float fovRad = Fov() * DX_PI_F / 180.0f;
    constexpr float debugFar = 80.0f;
    const float halfHeight = tanf(fovRad * 0.5f) * debugFar;
    const float halfWidth = halfHeight * aspectRatio;
    const glm::vec3 farCenter = eye + forward * debugFar;
    
    const glm::vec3 p1 = farCenter + up * halfHeight + right * halfWidth;
    const glm::vec3 p2 = farCenter + up * halfHeight - right * halfWidth;
    const glm::vec3 p3 = farCenter - up * halfHeight - right * halfWidth;
    const glm::vec3 p4 = farCenter - up * halfHeight + right * halfWidth;

    const int color = GetColor(200, 200, 200);

    DrawTriangle3D({eye.x, eye.y, eye.z}, {p1.x, p1.y, p1.z}, {p2.x, p2.y, p2.z}, color, false);
    DrawTriangle3D({eye.x, eye.y, eye.z}, {p2.x, p2.y, p2.z}, {p3.x, p3.y, p3.z}, color, false);
    DrawTriangle3D({eye.x, eye.y, eye.z}, {p3.x, p3.y, p3.z}, {p4.x, p4.y, p4.z}, color, false);
    DrawTriangle3D({eye.x, eye.y, eye.z}, {p4.x, p4.y, p4.z}, {p1.x, p1.y, p1.z}, color, false);
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::CineMachine::CineMachineVirtualCamera);
#pragma endregion
