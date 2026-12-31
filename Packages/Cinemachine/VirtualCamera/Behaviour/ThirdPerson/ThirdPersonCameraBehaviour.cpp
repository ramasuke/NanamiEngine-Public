#include "ThirdPersonCameraBehaviour.h"
#include "Packages/Cinemachine/Brain/CinemachineCameraBrain.h"
#include <DxLib.h>
#include "Engine/Core/Application/Configuration/ApplicationConfiguration.h"
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Engine/Module/Physics/Engine_Physics_Physics.h"
#include "Engine/Module/Physics/RaycastHit/Engine_Physics_RaycastHit.h"
#include "Engine/Module/Physics/Layer/Engine_Physics_PhysicsLayer.h"
#include "Packages/Cinemachine/VirtualCamera/Behaviour/IVirtualCameraTarget.h"
#include <glm/gtx/rotate_vector.hpp>
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace
{
    constexpr float STICK_MAX       = 32767.0f;
    constexpr int   STICK_DEAD_ZONE = 8000;
    // NOTE: カメラが止まったら数フレームで固定が外れた扱いにする
    constexpr double MOUSE_PIN_HOLD_SECS = 0.1;
}

namespace NanamiEngine::CineMachine::Behaviour
{
    // NOTE: 初回の差分が大きくても固定していない扱いになるよう、十分昔にしておく
    double ThirdPersonCameraBehaviour::lastMousePinnedSecs_ = -MOUSE_PIN_HOLD_SECS * 100.0;
    bool ThirdPersonCameraBehaviour::isCursorReleased_ = false;

    void ThirdPersonCameraBehaviour::SetTarget(const std::shared_ptr<Module::GameObject::IGameObject>& target)
    {
        target_ = target;
        RequireComponent<VirtualCameraFollowBehaviour>()->SetTarget(target);
        RequireComponent<VirtualCameraLookAtBehaviour>()->SetTarget(target);
    }

    void ThirdPersonCameraBehaviour::SetLookAtOffsetPos(const glm::vec3& offsetPos)
    {
        lookAtOffsetPos_ = offsetPos;
        lookAt_->SetOffsetPos(lookAtOffsetPos_);
    }

    void ThirdPersonCameraBehaviour::SetEnableLockMousePos(const bool enable)
    {
        isLockMousePos_ = enable;
    }

    void ThirdPersonCameraBehaviour::SetEnableImmediateApply(const bool enable)
    {
        isImmediateApply_ = enable;
    }

    bool ThirdPersonCameraBehaviour::IsMousePinned()
    {
        return Time::RealtimeSinceStartup() - lastMousePinnedSecs_ < MOUSE_PIN_HOLD_SECS;
    }

    void ThirdPersonCameraBehaviour::OnAwake()
    {
        follow_ = RequireComponent<VirtualCameraFollowBehaviour>();
        lookAt_ = RequireComponent<VirtualCameraLookAtBehaviour>();
    }

    void ThirdPersonCameraBehaviour::OnCameraUpdate()
    {
        if (!target_)
            return;

        // NOTE: 無効でも呼ばれるのでここで止める。Follow/LookAt は最後の offset のまま追従する
        if (!IsEnable())
        {
            isMouseDeltaStale_ = true;
            SetCursorReleased(false);
            return;
        }

        UpdateMouseInput();
        UpdateGamepadInput();

        pitch_ = std::clamp(pitch_, minPitch_, maxPitch_);

        UpdateFollowTargetBehaviour();
        UpdateLookAtTargetBehaviour();
    }

    void ThirdPersonCameraBehaviour::UpdateMouseInput()
    {
        // NOTE: Alt 押下中は固定もカメラ回転もしない。離した最初の差分は stale として捨てる
        const bool altDown = CheckHitKey(KEY_INPUT_LALT) != 0 || CheckHitKey(KEY_INPUT_RALT) != 0;
        SetCursorReleased(altDown);
        if (altDown)
        {
            isMouseDeltaStale_ = true;
            return;
        }

        int mouseX, mouseY;
        GetMousePoint(&mouseX, &mouseY);
        
        // NOTE: ウィンドウサイズが変わっても追従するよう毎回求める
        const int centerX = Core::Application::Configuration::AppConfiguration::GetWindowWidth () / 2;
        const int centerY = Core::Application::Configuration::AppConfiguration::GetWindowHeight() / 2;

        const int dx = mouseX - centerX;
        const int dy = mouseY - centerY;

        if (isLockMousePos_)
        {
            SetMousePoint(centerX, centerY);
            lastMousePinnedSecs_ = Time::RealtimeSinceStartup();
        }

        // NOTE: 無効の間はカーソルが自由に動き、戻った最初の差分でカメラが跳ねるので捨てる
        if (isMouseDeltaStale_)
        {
            isMouseDeltaStale_ = false;
            return;
        }

        yaw_   += dx * mouseSensitivity_;
        pitch_ -= dy * mouseSensitivity_;
    }

    void ThirdPersonCameraBehaviour::SetCursorReleased(const bool released)
    {
        if (released == isCursorReleased_)
            return;

        isCursorReleased_ = released;
        // NOTE: エディタは OS カーソルを常に出しているので、消しているゲームだけ切り替える
        using namespace Core::Application::Configuration;
        if constexpr (APPLICATION_MODE == ApplicationMode::Game)
            SetMouseDispFlag(released ? TRUE : FALSE);
    }

    void ThirdPersonCameraBehaviour::UpdateGamepadInput()
    {
        XINPUT_STATE xi{};
        if (GetJoypadXInputState(DX_INPUT_PAD1, &xi) != 0)
            return;

        auto NormalizeStick = [](SHORT v)
        {
            if (std::abs(v) < STICK_DEAD_ZONE)
                return 0.0f;
            return static_cast<float>(v) / STICK_MAX;
        };

        const float rx = NormalizeStick(xi.ThumbRX);
        const float ry = NormalizeStick(xi.ThumbRY);

        yaw_   += rx * mouseSensitivity_ * 15.0f;
        pitch_ += ry * mouseSensitivity_ * 15.0f;
    }

    void ThirdPersonCameraBehaviour::UpdateFollowTargetBehaviour() const
    {
        const glm::vec3 targetPos = IVirtualCameraTarget::PositionOf(*target_.get());
        const glm::vec3 lookAtPos = targetPos + lookAtOffsetPos_;

        const glm::mat4 rotY = glm::rotate(glm::mat4(1.0f), yaw_,   glm::vec3(0,1,0));
        const glm::mat4 rotX = glm::rotate(glm::mat4(1.0f), pitch_, glm::vec3(1,0,0));
        const glm::mat4 rot  = rotY * rotX;

        const glm::vec3 offset(0, 0, distance_);
        const glm::vec3 rotatedOffset = glm::vec3(rot * glm::vec4(offset, 1.0f));

        // NOTE: 壁などにめり込まないよう、Playerからカメラへrayを飛ばして位置を補正する
        const glm::vec3 adjustedOffset = ResolveCameraCollision(rotatedOffset);

        follow_->followOffset_ = (lookAtPos + adjustedOffset) - targetPos;
    }

    glm::vec3 ThirdPersonCameraBehaviour::ResolveCameraCollision(const glm::vec3& desiredOffset) const
    {
        const float distance = glm::length(desiredOffset);
        if (distance <= 0.0f)
            return desiredOffset;

        // NOTE: 追従対象の注視点を起点に、カメラの理想位置へ向けてrayを飛ばす
        const glm::vec3 origin    = IVirtualCameraTarget::PositionOf(*target_.get()) + lookAtOffsetPos_;
        const glm::vec3 direction = desiredOffset / distance;

        Module::Physics::LayerMask mask = Module::Physics::CreateLayerMask();
        Module::Physics::AddLayer(mask, Module::Physics::Layer::Default);

        // NOTE: Ray だと壁際で Near 平面がめり込むので、collisionRadius_ の球で位置を決める
        Module::Physics::RaycastHit hit = Module::Physics::SphereCast(origin, collisionRadius_, direction, distance, mask);
        if (hit.Hit() && hit.Distance() <= 0.0f)
        {
            // NOTE: 始点で既に球が壁に重なっていると位置が決まらないので、Ray にフォールバックする
            hit = Module::Physics::Raycast(origin, direction, distance, mask);
        }
        if (!hit.Hit())
            return desiredOffset;

        // NOTE: 障害物の少し手前にカメラを配置する
        const float adjustedDistance = std::max(0.0f, hit.Distance() - collisionBuffer_);

        return direction * adjustedDistance;
    }

    void ThirdPersonCameraBehaviour::UpdateLookAtTargetBehaviour() const
    {
        // NOTE: pitchでも回すと見上げた時に注視点がカメラ側へ回り込み、プレイヤーが画面外へ出るためyawのみ
        const glm::mat4 rotY = glm::rotate(glm::mat4(1.0f), yaw_, glm::vec3(0,1,0));

        const auto rotatedOffset = glm::vec3(rotY * glm::vec4(lookAtOffsetPos_, 1.0f));

        lookAt_->SetOffsetPos(rotatedOffset);
    }

    void ThirdPersonCameraBehaviour::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("minPitch_", minPitch_);
        LibCore::ImGuiHelper::OnDrawInputField("maxPitch_", maxPitch_);
        LibCore::ImGuiHelper::OnDrawInputField("mouseSensitivity_", mouseSensitivity_);
        LibCore::ImGuiHelper::OnDrawInputField("distance_", distance_);
        LibCore::ImGuiHelper::OnDrawInputField("collisionBuffer_", collisionBuffer_);
        LibCore::ImGuiHelper::OnDrawInputField("collisionRadius_", collisionRadius_);
        LibCore::ImGuiHelper::OnDrawInputField("target_", target_);
        LibCore::ImGuiHelper::OnDrawInputField("follow_", follow_);
        LibCore::ImGuiHelper::OnDrawInputField("lookAt_", lookAt_);
        LibCore::ImGuiHelper::OnDrawInputField("followOffsetPos_", followOffsetPos_);
        LibCore::ImGuiHelper::OnDrawInputField("lookAtOffsetPos_", lookAtOffsetPos_);
        LibCore::ImGuiHelper::OnDrawInputField("cameraBrain_", cameraBrain_);
        LibCore::ImGuiHelper::OnDrawInputField("isImmediateApply_", isImmediateApply_);
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace CineMachine = NanamiEngine::CineMachine;
namespace LifeCycleCallback = NanamiEngine::Module::LifeCycleCallback;
ENGINE_REGISTER_COMPONENT(CineMachine::Behaviour::ThirdPersonCameraBehaviour);
NANAMI_REGISTER_POLYMORPHIC_RELATION(LifeCycleCallback::IAwakable, NanamiEngine::CineMachine::Behaviour::ThirdPersonCameraBehaviour);
NANAMI_REGISTER_POLYMORPHIC_RELATION(CineMachine::IVirtualCameraBehaviour, NanamiEngine::CineMachine::Behaviour::ThirdPersonCameraBehaviour);
#pragma endregion
