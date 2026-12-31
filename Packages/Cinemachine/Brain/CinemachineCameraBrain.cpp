#include "CinemachineCameraBrain.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Engine/Core/Application/Configuration/DebugDraw/ApplicationConfiguration_DebugDraw.h"
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Core/Application/Window/Main/Game/GameWindow.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Physics/Engine_Physics_Physics.h"
#include "Engine/Module/Physics/Layer/Engine_Physics_PhysicsLayer.h"
#include "Engine/LibCore/Tween/Ease/Ease.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

NanamiEngine::CineMachine::CinemachineCameraBrain* NanamiEngine::CineMachine::CinemachineCameraBrain::cameraBrain_ = nullptr;

NanamiEngine::CineMachine::CinemachineCameraBrain::~CinemachineCameraBrain()
{
    if (cameraBrain_ == this)
    {
        cameraBrain_ = nullptr;
    }
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnAwake()
{
    
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnStart()
{
    
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnLateUpdate()
{
    // NOTE: 切り替え時の補間先が古くならないよう、非アクティブなカメラも重複なく1回ずつ更新する
    std::vector<const CineMachineVirtualCamera*> updatedCameras;
    updatedCameras.reserve(virtualCameras_.size());
    for (const auto& virtualCamera : virtualCameras_)
    {
        const auto camera = virtualCamera.get();
        if (!camera || std::ranges::find(updatedCameras, camera.get()) != updatedCameras.end())
            continue;

        updatedCameras.push_back(camera.get());
        camera->UpdateBehaviours();
    }

    if (!currentVirtualCamera_)
        return;

    const glm::vec3 targetPos = currentVirtualCamera_->Transform().GetWorldPos();
    const glm::quat targetRot = currentVirtualCamera_->Transform().GetWorldRot();
    const float     targetFov = currentVirtualCamera_->Fov();

    if (!hasSmoothedPose_)
    {
        smoothedPos_ = Transform().GetWorldPos();
        smoothedRot_ = Transform().GetWorldRot();
        smoothedFov_ = targetFov;
        hasSmoothedPose_ = true;
    }

    const float dt = Time::DeltaTime();

    // NOTE: カメラが切り替わったら今の姿勢から補間する。最初のカメラは補間しない
    const CineMachineVirtualCamera* targetCamera = currentVirtualCamera_.get().get();
    if (targetCamera != blendTargetCamera_)
    {
        // NOTE: 切り替え先のカメラが補間を指定していればそちらを使う
        blend_ = targetCamera->CustomBlendIn().value_or(BlendIn{ cameraBlendDuration_secs_, LibCore::EaseType::SmoothStep });
        if (blendTargetCamera_ != nullptr && blend_.duration_secs > 0.0f)
        {
            isBlending_   = true;
            blendElapsed_ = 0.0f;
            blendFromPos_ = smoothedPos_;
            blendFromRot_ = smoothedRot_;
            blendFromFov_ = smoothedFov_;
        }
        blendTargetCamera_ = targetCamera;
    }

    if (isBlending_)
    {
        blendElapsed_ += dt;
        const float rate = std::clamp(blendElapsed_ / blend_.duration_secs, 0.0f, 1.0f);
        const float t    = LibCore::Tween::Ease(blend_.ease).Ease(rate);
        // NOTE: 行き先は毎フレームのtargetなので、移動中のカメラにも追従したまま合流する
        smoothedPos_ = glm::mix(blendFromPos_, targetPos, t);
        smoothedRot_ = glm::slerp(blendFromRot_, targetRot, t);
        smoothedFov_ = glm::mix(blendFromFov_, targetFov, t);
        if (rate >= 1.0f)
            isBlending_ = false;
    }
    else if (currentVirtualCamera_->WantsImmediateApply())
    {
        smoothedPos_ = targetPos;
        smoothedRot_ = targetRot;
        smoothedFov_ = targetFov;
    }
    else
    {
        // NOTE: 補間の起点は揺れを含まない smoothedPos_ / smoothedRot_ にする
        smoothedPos_ = glm::mix(smoothedPos_, targetPos, 1.0f - std::exp(-positionLerpSpeed_secs_ * dt));
        smoothedRot_ = glm::slerp(smoothedRot_, targetRot, 1.0f - std::exp(-rotationSlerpSpeed_secs_ * dt));
        smoothedFov_ = glm::mix(smoothedFov_, targetFov, 1.0f - std::exp(-fovLerpSpeed_secs_ * dt));
    }
    Transform().SetWorldPos(smoothedPos_);
    Transform().SetWorldRot(smoothedRot_);

    // NOTE: アクティブな VirtualCamera が切り替わったことをビヘイビアに通知する
    if (currentVirtualCamera_.get().get() != liveCamera_)
    {
        liveCamera_ = currentVirtualCamera_.get().get();
        currentVirtualCamera_->OnBecameLive();
    }

    // NOTE: 補間後にオフセットを加えるビヘイビアのコールバック
    currentVirtualCamera_->MainCameraCallback();

    // NOTE: コールバックで動いた後の Transform でカメラを確定する
    const glm::vec3 finalPos = Transform().GetWorldPos();
    const glm::quat finalRot = Transform().GetWorldRot();
    const glm::vec3 forward   = finalRot * glm::vec3(0, 0, 1);

    appliedFov_  = smoothedFov_;
    appliedNear_ = CalculateSafeNear(finalPos, finalRot);

    SetupCamera_Perspective(appliedFov_ * DX_PI_F / 180.0f);
    SetCameraNearFar(appliedNear_, cameraFar_);
    SetCameraPositionAndTarget_UpVecY(
        {finalPos.x, finalPos.y, finalPos.z},
        {finalPos.x + forward.x, finalPos.y + forward.y, finalPos.z + forward.z}
    );
}

float NanamiEngine::CineMachine::CinemachineCameraBrain::CalculateSafeNear(const glm::vec3& cameraPos, const glm::quat& cameraRot) const
{
    int screenWidth, screenHeight;
    GetScreenState(&screenWidth, &screenHeight, nullptr);
    if (screenHeight <= 0)
        return cameraNear_;

    const float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    const float tanHalfFov  = std::tan(appliedFov_ * DX_PI_F / 180.0f * 0.5f);

    const glm::vec3 forward = cameraRot * glm::vec3(0, 0, 1);
    const glm::vec3 right   = cameraRot * glm::vec3(1, 0, 0) * (tanHalfFov * aspectRatio);
    const glm::vec3 up      = cameraRot * glm::vec3(0, 1, 0) * tanHalfFov;

    // NOTE: near=1 のときのNear平面の中心と四隅
    const std::array<glm::vec3, 5> nearPlanePoints = {
        forward,
        forward + right + up,
        forward + right - up,
        forward - right + up,
        forward - right - up,
    };

    const NanamiEngine::Module::Physics::LayerMask mask = nearClipLayerMask_;

    // NOTE: 球の重なり判定はメッシュの三角形を枝刈りできず重いため、最近傍で打ち切れるレイで調べる
    float safeNear = cameraNear_;
    for (const glm::vec3& point : nearPlanePoints)
    {
        const float pointDistanceScale = glm::length(point);
        const NanamiEngine::Module::Physics::RaycastHit hit = NanamiEngine::Module::Physics::Raycast(cameraPos, point, cameraNear_ * pointDistanceScale, mask);
        if (hit.Hit())
            safeNear = std::min(safeNear, hit.Distance() / pointDistanceScale * nearClipMargin_);
    }

    const float lowerNear = std::min(minCameraNear_, cameraNear_);
    return std::clamp(safeNear, lowerNear, cameraNear_);
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnDestroy()
{
    // WARNING: static な cameraBrain_ は自動でクリアされないので、ここで外さないとダングリングになる
    if (cameraBrain_ == this)
        cameraBrain_ = nullptr;
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnDebugRender()
{
    if (currentVirtualCamera_)
    {
        if (!NanamiEngine::Core::Application::ApplicationBase::GameWindow()->IsPlayMode())
        {
            smoothedPos_ = currentVirtualCamera_->Transform().GetWorldPos();
            smoothedRot_ = currentVirtualCamera_->Transform().GetWorldRot();
            // NOTE: OnUpdateが回らない編集モードでも、錐台表示が現在のFOVを映すようにする
            smoothedFov_ = currentVirtualCamera_->Fov();
            appliedFov_  = smoothedFov_;
            hasSmoothedPose_ = true;
            Transform().SetWorldPos(smoothedPos_);
            Transform().SetWorldRot(smoothedRot_);
        }
        else
        {
            Transform().SetWorldPos(Transform().GetWorldPos());
            Transform().SetWorldRot(Transform().GetWorldRot());
        }
    }

    if (NanamiEngine::Core::Application::Configuration::DebugDrawConfiguration::ShouldDrawMainCameraFrustum())
        OnDebugCameraFovRender();
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnDebugCameraFovRender() const
{
    const glm::vec3 eye = Transform().GetWorldPos();
    const glm::quat rot = Transform().GetWorldRot();

    const glm::vec3 forward = rot * glm::vec3(0, 0, 1);
    const glm::vec3 up      = rot * glm::vec3(0, 1, 0);
    const glm::vec3 right   = rot * glm::vec3(1, 0, 0);

    int screenWidth, screenHeight;
    GetScreenState(&screenWidth, &screenHeight, nullptr);

    const float     fovRad      = appliedFov_ * DX_PI_F / 180.0f;
    constexpr float debugFar    = 80.0f;

    const float aspectRatio = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    const float halfHeight  = tanf(fovRad * 0.5f) * debugFar;
    const float halfWidth   = halfHeight * aspectRatio;
    const glm::vec3 farCenter = eye + forward * debugFar;

    const glm::vec3 p1 = farCenter + up * halfHeight + right * halfWidth;
    const glm::vec3 p2 = farCenter + up * halfHeight - right * halfWidth;
    const glm::vec3 p3 = farCenter - up * halfHeight - right * halfWidth;
    const glm::vec3 p4 = farCenter - up * halfHeight + right * halfWidth;

    const int color = GetColor(255, 255, 0);

    DrawTriangle3D({eye.x, eye.y, eye.z}, {p1.x, p1.y, p1.z}, {p2.x, p2.y, p2.z}, color, false);
    DrawTriangle3D({eye.x, eye.y, eye.z}, {p2.x, p2.y, p2.z}, {p3.x, p3.y, p3.z}, color, false);
    DrawTriangle3D({eye.x, eye.y, eye.z}, {p3.x, p3.y, p3.z}, {p4.x, p4.y, p4.z}, color, false);
    DrawTriangle3D({eye.x, eye.y, eye.z}, {p4.x, p4.y, p4.z}, {p1.x, p1.y, p1.z}, color, false);
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::OnDrawGui()
{
    if (currentVirtualCamera_)
    {
        ImGui::Text(("currentVirtualCameraPriority: " + std::to_string(currentVirtualCamera_->Priority().CurrentValue())).c_str());
    }
    else
    {
        ImGui::Text("currentVirtualCameraPriority: none");
    }
    LibCore::ImGuiHelper::OnDrawInputField("currentVirtualCamera_", currentVirtualCamera_);

    LibCore::ImGuiHelper::OnDrawInputField("virtualCameras_", virtualCameras_, [this]
    {
        if (ImGui::Button("Add"))
        {
            virtualCameras_.emplace_back();
        }
    });
    
    LibCore::ImGuiHelper::OnDrawInputField("positionLerpSpeed_secs_"  , positionLerpSpeed_secs_   );
    LibCore::ImGuiHelper::OnDrawInputField("rotationSlerpSpeed_secs_" , rotationSlerpSpeed_secs_  );
    LibCore::ImGuiHelper::OnDrawInputField("fovLerpSpeed_secs_"       , fovLerpSpeed_secs_        );
    LibCore::ImGuiHelper::OnDrawInputField("cameraBlendDuration_secs_", cameraBlendDuration_secs_ );
    LibCore::ImGuiHelper::OnDrawInputField("fov_ (default)"           , fov_                      );
    LibCore::ImGuiHelper::OnDrawInputField("cameraNear_"              , cameraNear_               );
    LibCore::ImGuiHelper::OnDrawInputField("cameraFar_"               , cameraFar_                );
    LibCore::ImGuiHelper::OnDrawInputField("minCameraNear_"           , minCameraNear_            );
    LibCore::ImGuiHelper::OnDrawInputField("nearClipMargin_"          , nearClipMargin_           );
    NanamiEngine::Module::Physics::PhysicsLayers::DrawMaskGui("nearClipLayerMask_", nearClipLayerMask_);
    ImGui::Text(("appliedNear: " + std::to_string(appliedNear_)).c_str());
    ImGui::Text(("appliedFov: "  + std::to_string(appliedFov_)).c_str());
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::ApplyVirtualCameraMatrix() const
{
    Transform().SetWorldMatrix(currentVirtualCamera_->Transform().GetWorldMatrix());
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::ApplyVirtualCameraMatrix(
    const CineMachineVirtualCamera& virtualCamera) const
{
    Transform().SetWorldMatrix(virtualCamera.Transform().GetWorldMatrix());
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::SnapToVirtualCamera(const CineMachineVirtualCamera& virtualCamera)
{
    // NOTE: Transform だけ書き換えても次の更新で smoothedPos_ から補間し直されるので、起点ごと合わせる
    smoothedPos_ = virtualCamera.Transform().GetWorldPos();
    smoothedRot_ = virtualCamera.Transform().GetWorldRot();
    smoothedFov_ = virtualCamera.Fov();
    hasSmoothedPose_ = true;
    // NOTE: スナップ先への切り替え補間は不要
    blendTargetCamera_ = &virtualCamera;
    isBlending_ = false;
    Transform().SetWorldPos(smoothedPos_);
    Transform().SetWorldRot(smoothedRot_);
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::SubscribeVirtualCamera(const std::weak_ptr<CineMachineVirtualCamera>& virtualCamera)
{
    const auto camera = virtualCamera.lock();
    if (cameraBrain_ == nullptr || !camera)
        return;

    cameraBrain_->virtualCameras_.emplace_back(virtualCamera);
    camera->Priority().Subscribe(
            [](int)
            {
                // NOTE: Brain が先に破棄された後で Priority が変わることがある
                if (cameraBrain_ == nullptr || cameraBrain_->virtualCameras_.empty())
                    return;

                const auto highestPriorityVirtualCamera
                    = *std::ranges::max_element(cameraBrain_->virtualCameras_,
                            [](auto& a, auto& b)
                            {
                                return a->Priority().CurrentValue() < b->Priority().CurrentValue();
                            });

                cameraBrain_->currentVirtualCamera_ = highestPriorityVirtualCamera;
            }).AddTo(camera.get());
}

void NanamiEngine::CineMachine::CinemachineCameraBrain::UnSubscribeVirtualCamera(
    const std::weak_ptr<CineMachineVirtualCamera>& virtualCamera)
{
    if (cameraBrain_ == nullptr)
        return;

    if (cameraBrain_->virtualCameras_.empty())
        return;
    
    std::erase_if(cameraBrain_->virtualCameras_,
        [&](const Core::Object::Field<CineMachineVirtualCamera>& camera)
        {
            return camera.get() == virtualCamera.lock();
        });

    if (cameraBrain_->virtualCameras_.empty())
        return;

    cameraBrain_->currentVirtualCamera_ =
        *std::ranges::max_element(
            cameraBrain_->virtualCameras_,
            [](auto& a, auto& b)
            {
                const auto cameraA = a.get();
                const auto cameraB = b.get();
                if (!cameraB) return false;
                if (!cameraA) return true;
                return cameraA->Priority().CurrentValue()
                     < cameraB->Priority().CurrentValue();
            });
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(NanamiEngine::CineMachine::CinemachineCameraBrain);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::Module::LifeCycleCallback::ILateUpdatable, NanamiEngine::CineMachine::CinemachineCameraBrain);
#pragma endregion
