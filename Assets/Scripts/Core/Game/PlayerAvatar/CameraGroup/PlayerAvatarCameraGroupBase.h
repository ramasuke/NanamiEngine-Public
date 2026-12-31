#pragma once
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Packages/Cinemachine/VirtualCamera/CineMachineVirtualCamera.h>

namespace GameCore::PlayerAvatar
{
    constexpr auto ENABLE_CURRENT_CAMERA_PRIORITY = 0;
    
    class PlayerAvatarCameraGroupBase : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        virtual ~PlayerAvatarCameraGroupBase() override = default;
        [[nodiscard]] std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> FollowFromBehind() const;
        [[nodiscard]] std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> LockOnCamera() const;
        void ChangeCamera(const std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera>& camera);
        virtual void Init(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& playerAvatarObject);
        [[nodiscard]] NanamiEngine::CineMachine::CineMachineVirtualCamera& CurrentCamera() const { return *currentCamera_.lock(); }

        // NOTE: 敵をロックオンしてカメラを切り替える。target が nullptr なら何もしない
        void EngageLockOn(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& target);
        // NOTE: ロックオンを解除し、FollowFromBehind カメラへ戻す
        void ReleaseLockOn();
        [[nodiscard]] bool IsLockedOn() const { return isLockedOn_; }
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> LockOnTarget() const { return lockOnTarget_; }

        void SetLockOnCandidate(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& candidate) { lockOnCandidate_ = candidate; }
        [[nodiscard]] std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> LockOnCandidate() const { return lockOnCandidate_; }

    private:
        [[serialize(0)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera) followFromBehindCamera_;
        [[serialize(3)]] FIELD(NanamiEngine::CineMachine::CineMachineVirtualCamera) lockOnCamera_;

        std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera> currentCamera_;

        std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> lockOnTarget_;
        std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> lockOnCandidate_;
        bool isLockedOn_ = false;

#pragma region Serialization Function
public:
void BasedOnDrawgui() override;

template<class Archive>
void save(Archive& archive, const std::uint32_t version) const {
    archive(cereal::base_class<ComponentBase>(this));
    archive(CEREAL_NVP(followFromBehindCamera_));
    archive(CEREAL_NVP(lockOnCamera_));
}

template<class Archive>
void load(Archive& archive, const std::uint32_t version) {
    archive(cereal::base_class<ComponentBase>(this));
    if (version >= 0) archive(CEREAL_NVP(followFromBehindCamera_));
    if (version >= 3) archive(CEREAL_NVP(lockOnCamera_));
}
#pragma endregion
};
}

CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::PlayerAvatarCameraGroupBase, 3);
