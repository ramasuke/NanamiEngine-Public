#include "PlayerAvatarCameraGroupBase.h"

#include <Packages/Cinemachine/VirtualCamera/Behaviour/LockOn/LockOnCameraBehaviour.h>
#include <Packages/Cinemachine/VirtualCamera/Behaviour/Shake/ShakeCameraBehaviour.h>
#include <Packages/Cinemachine/VirtualCamera/Behaviour/ThirdPerson/ThirdPersonCameraBehaviour.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::PlayerAvatar
{
    std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> PlayerAvatarCameraGroupBase::FollowFromBehind() const
    {
        return followFromBehindCamera_.get();
    }

    std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> PlayerAvatarCameraGroupBase::LockOnCamera() const
    {
        return lockOnCamera_.get();
    }

    void PlayerAvatarCameraGroupBase::ChangeCamera(const std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera>& camera)
    {
        if (currentCamera_.expired())
            return;

        currentCamera_.lock()->OnDisable();
        currentCamera_ = camera;
        currentCamera_.lock()->SetPriority(ENABLE_CURRENT_CAMERA_PRIORITY);
    }

    void PlayerAvatarCameraGroupBase::Init(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& playerAvatarObject)
    {
        auto& followCamera = followFromBehindCamera_->Components();
        auto weakCamera =  followCamera.Catch<NanamiEngine::CineMachine::Behaviour::ThirdPersonCameraBehaviour>();
        auto camera = weakCamera.lock();
        camera->SetTarget(playerAvatarObject);
        currentCamera_ = followFromBehindCamera_.get();

        auto shakeCamera = followCamera.Catch<NanamiEngine::CineMachine::Behaviour::ShakeCameraBehaviour>().lock();
        lockOnCamera_->Components().Catch<NanamiEngine::CineMachine::Behaviour::LockOnCameraBehaviour>().lock()->SetFollowTarget(playerAvatarObject);
        // NOTE: ロックオン開始まで優先度を最低にして、FollowFromBehind の妨げにしない
        lockOnCamera_->OnDisable();
    }

    void PlayerAvatarCameraGroupBase::EngageLockOn(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& target)
    {
        if (!target || !lockOnCamera_)
            return;

        lockOnCamera_->Components().Catch<NanamiEngine::CineMachine::Behaviour::LockOnCameraBehaviour>().lock()->SetLockOnTarget(target, target);
        // NOTE: ロック中の切り替えではカメラはそのまま
        if (!isLockedOn_)
            ChangeCamera(LockOnCamera());
        lockOnTarget_ = target;
        isLockedOn_ = true;
    }

    void PlayerAvatarCameraGroupBase::ReleaseLockOn()
    {
        if (!isLockedOn_)
            return;

        if (lockOnCamera_)
            lockOnCamera_->Components().Catch<NanamiEngine::CineMachine::Behaviour::LockOnCameraBehaviour>().lock()->ClearLockOnTarget();

        ChangeCamera(FollowFromBehind());
        lockOnTarget_.reset();
        isLockedOn_ = false;
    }

    void PlayerAvatarCameraGroupBase::BasedOnDrawgui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("followFromBehindCamera_", followFromBehindCamera_);
        LibCore::ImGuiHelper::OnDrawInputField("lockOnCamera_", lockOnCamera_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GameCore::PlayerAvatar::PlayerAvatarCameraGroupBase);
#pragma endregion
