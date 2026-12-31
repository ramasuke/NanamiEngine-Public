#pragma once
#include <functional>
#include <memory>

#include <glm/vec3.hpp>
#include "IPlayerAvatarState.h"
#include "Scripts/Core/Game/PlayerAvatar/State/Action/PlayerAvatarStateAction.h"
#include "Scripts/Core/Game/PlayerAvatar/State/Condition/PlayerAvatarStateCondition.h"
#include "Scripts/Core/Game/PlayerAvatar/State/Transition/PlayerAvatarStateTransition.h"
#include "Scripts/Core/Game/PlayerAvatar/CameraGroup/PlayerAvatarCameraGroupBase.h"
#include "Scripts/Core/Game/PlayerAvatar/Input/PlayerAvatarInput_void.h"
#include "Scripts/Core/Game/PlayerAvatar/LockOnTarget/PlayerAvatarLockOn.h"
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>

namespace NanamiEngine::Module::Component
{
    class Animator;
}

namespace GameCore::PlayerAvatar
{
    // NOTE: 値オブジェクト
    template <typename ContextT, typename StateTypeT>
    struct PlayerAvatarStateArgs final
    {
        explicit PlayerAvatarStateArgs(const std::shared_ptr<ContextT>& context, const std::function<void(StateTypeT)>& onChangeState)
            : context_      (context      )
            , onChangeState_(onChangeState)
        {
        }

        [[nodiscard]] const std::shared_ptr<ContextT>&       Context      () const { return context_;       }
        [[nodiscard]] const std::function<void(StateTypeT)>& OnChangeState() const { return onChangeState_; }

    private:
        std::shared_ptr<ContextT>       context_;
        std::function<void(StateTypeT)> onChangeState_;
    };

    // NOTE: PlayerAvatar の State に共通する処理
    template <typename ContextT, typename StateTypeT, typename AnimationTypeT, typename TransitionVisitorT>
    class PlayerAvatarStateBase : public IPlayerAvatarState
    {
    public:
        using Args = PlayerAvatarStateArgs<ContextT, StateTypeT>;

        explicit PlayerAvatarStateBase(const Args& args)
            : stateDuring_secs_(0.0f                )
            , context_         (args.Context()      )
            , onChangeState_   (args.OnChangeState())
        {
        }

        virtual ~PlayerAvatarStateBase() override = default;
        [[nodiscard]] virtual AnimationTypeT AnimationType() const = 0;
        [[nodiscard]] virtual PlayerAvatarControlAcceptance ControlAcceptance() const = 0;
        // NOTE: このStateから起こりうる遷移とState内の操作を評価順に宣言する。表示にも使うので副作用を持たせないこと
        virtual void VisitTransitions(TransitionVisitorT& visitor) const {}

        void OnEnter() override
        {
            ResetDuringTime();
            DoEnter();
        }

        void OnUpdate() override
        {
            DoUpdate();
            stateDuring_secs_ += NanamiEngine::Time::DeltaTime();
        }

        void OnFixedUpdate() override
        {
            DoFixedUpdate();
        }

        void OnExit() override
        {
            DoExit();
        }

    private:
        float stateDuring_secs_;
        std::shared_ptr<ContextT> context_;
        std::function<void(StateTypeT)> onChangeState_;

    protected:
        // NOTE: 以下 Template Method パターン
        virtual void DoEnter      () = 0;
        virtual void DoUpdate     () = 0;
        virtual void DoFixedUpdate() = 0;
        virtual void DoExit       () = 0;

        // NOTE: UpdateLockOn で新しくロックオンした時に呼ばれる
        virtual void OnLockOnEngaged() const {}

    protected:
        // NOTE: 以下サンドボックスパターン。派生 State が使うパラメータと行動の窓口
        [[nodiscard]] ContextT&                             Context      () const { return *context_; }
        [[nodiscard]] NanamiEngine::Module::GameObject::IGameObject&              Player       () const { return *Context().PlayerAvatarObject(); }
        [[nodiscard]] NanamiEngine::Module::Component::Animator&                  Animator     () const { return Context().PlayerAvatarAnimator(); }
        [[nodiscard]] NanamiEngine::Module::Component::RigidBody&                 RigidBody    () const { return Context().PlayerAvatarRigidBody(); }
        [[nodiscard]] NanamiEngine::Module::GameObject::Transform&                Transform    () const { return Context().PlayerAvatarTransform(); }
        [[nodiscard]] auto&                                 Input        () const { return Context().Input(); }
        [[nodiscard]] auto&                                 Status       () const { return Context().Status(); }
        [[nodiscard]] auto&                                 CameraGroup  () const { return Context().Camera(); }
        [[nodiscard]] bool                                  ExpiredCamera() const { return Context().ExpiredCamera(); }
        [[nodiscard]] const auto&                           Resources    () const { return Context().Resources(); }
        [[nodiscard]] GamePlay::PlayerAvatar::InteractableArea& InteractableArea() const { return Context().InteractableArea(); }
        [[nodiscard]] State::PlayerAvatarStateCondition     Conditions   () const { return State::PlayerAvatarStateCondition(context_); }
        [[nodiscard]] State::PlayerAvatarStateAction        Actions      () const { return State::PlayerAvatarStateAction   (context_); }
        // WARNING: カメラと索敵範囲が生きている時だけ呼ぶこと
        [[nodiscard]] LockOnController                      LockOnControl() const { return LockOnController(Context().Camera(), Context().LockOnDetectionArea()); }

        void ResetDuringTime() { stateDuring_secs_ = 0.0f; }
        [[nodiscard]] float During_secs() const { return stateDuring_secs_; }
        void OnChangeState(const StateTypeT type) const { onChangeState_(type); }
        [[nodiscard]] const std::function<void(StateTypeT)>& OnChangeStateCallback() const { return onChangeState_; }

        // NOTE: 1回潰すだけだと重力で斜面を滑り出すので、留まるStateは毎 DoFixedUpdate で呼ぶ
        void HoldHorizontalVelocity() const
        {
            RigidBody().SetLinearVelocity(glm::vec3(0.0f, RigidBody().LinearVelocity().y, 0.0f));
        }

        void ChangeCamera(const std::weak_ptr<NanamiEngine::CineMachine::CineMachineVirtualCamera>& camera) const
        {
            Context().Camera().ChangeCamera(camera);
        }

        // NOTE: ロックオン中はロックオンカメラを維持し、そうでなければ背後のカメラへ切り替える
        void ChangeCameraByLockOn() const
        {
            if (ExpiredCamera())
                return;

            auto& cameraGroup = Context().Camera();
            ChangeCamera(cameraGroup.IsLockedOn() ? cameraGroup.LockOnCamera() : cameraGroup.FollowFromBehind());
        }

        // NOTE: LockOn 入力のトグル、ロック中の左右切り替え、対象が見えなくなった時の自動解除
        void UpdateLockOn() const
        {
            if (ExpiredCamera() || Context().ExpiredLockOnDetectionArea())
                return;

            auto& input = Context().Input();
            const int switchDirection = static_cast<int>(input.LockOnSwitchRight().IsPressed()) - static_cast<int>(input.LockOnSwitchLeft().IsPressed());
            if (LockOnControl().Update(Transform().GetWorldPos(), input.LockOn().IsPressed(), switchDirection))
                OnLockOnEngaged();
        }

        void VisitLockOnAction(TransitionVisitorT& visitor) const
        {
            if (ExpiredCamera())
                return;

            using ActionType = typename TransitionVisitorT::ActionType;
            const auto& cameraGroup = Context().Camera();
            const bool isLockedOn = cameraGroup.IsLockedOn();
            visitor.Action(
                isLockedOn ? ActionType::LockOnRelease : ActionType::LockOn,
                isLockedOn || !cameraGroup.LockOnCandidate().expired());
        }

        // NOTE: 真上へ跳び、ジャンプのクールダウンとスタミナ消費を始める
        void ApplyJump() const
        {
            auto& status = Context().Status();
            Actions().Jump(glm::vec3{0, 1, 0} * status.GetJumpPower());
            status.StartJumpCooldown();
            status.ConsumeJumpStamina();
        }

        // NOTE: 移動入力があればカメラ基準でその方向へ即座に向く。なければ今の向きのまま転がる
        void FaceAvoidRollingDirection() const
        {
            auto& input = Context().Input();
            if (!input.Move().IsUpdatePressed())
                return;

            const auto move = input.Move().ReadValue();
            Actions().FaceTowards(Actions().CameraRelativeDirection(glm::vec2(move.x, move.y)));
        }

        // NOTE: 回避中は自機の前方へ、出だしを速く終わり際を遅くした速度で進める
        void MoveAvoidRolling() const
        {
            const auto& resources = Context().Resources();
            const float duration_secs = Context().Status().AvoidRollingStateDuration_secs();
            const float t = duration_secs <= 0.0f ? 1.0f : glm::clamp(During_secs() / duration_secs, 0.0f, 1.0f);
            const float remaining = 1.0f - t;
            const float speed = resources.AvoidRollingEndSpeed() + (resources.AvoidRollingStartSpeed() - resources.AvoidRollingEndSpeed()) * remaining * remaining;

            const glm::vec3 forward = Transform().GetWorldRot() * glm::vec3(0.0f, 0.0f, -1.0f);
            const glm::vec3 flatForward(forward.x, 0.0f, forward.z);
            if (glm::dot(flatForward, flatForward) < 0.0001f)
                return;

            const glm::vec3 roll = Actions().LimitToWalkableSlope(glm::normalize(flatForward) * speed);
            RigidBody().SetLinearVelocity(roll + glm::vec3(0.0f, RigidBody().LinearVelocity().y, 0.0f));
        }
    };
}
