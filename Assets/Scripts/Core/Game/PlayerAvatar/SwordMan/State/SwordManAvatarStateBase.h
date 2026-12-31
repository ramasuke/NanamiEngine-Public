#pragma once
#include <optional>
#include <string>
#include <vector>

#include "SwordManAvatarStateType.h"
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include "Scripts/Core/Game/PlayerAvatar/State/PlayerAvatarStateBase.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/Animation/SwordManAvatarAnimation.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/InputAction/SwordManAvatarInputAction.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/Status/SwordManAvatarStatus.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Context/SwordManAvatarStateContext.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/Transition/SwordManAvatarStateTransition.h"
#include "Scripts/Core/Game/StatusParameter/MoveSpeed/MoveSpeed.h"

namespace NanamiEngine::Module::Asset
{
    class PrefabGameObjectFile;
}

namespace GameCore::PlayerAvatar::SwordMan
{
    using SwordManAvatarStateArgs = PlayerAvatarStateArgs<SwordManAvatarStateContext, SwordManAvatarStateType>;

    class SwordManAvatarStateBase : public PlayerAvatarStateBase<SwordManAvatarStateContext,
                                                                 SwordManAvatarStateType,
                                                                 SwordMan::AnimationType,
                                                                 ISwordManAvatarTransitionVisitor>
    {
    public:
        explicit SwordManAvatarStateBase(const SwordManAvatarStateArgs& args);

        virtual ~SwordManAvatarStateBase() override = default;
        [[nodiscard]] virtual bool MouseLock() { return true; }

    protected:
        struct MoveSpeedRamp
        {
            StatusParameter::MoveSpeed current;
            StatusParameter::MoveSpeed decelerationStart;
        };
        struct FootstepLatch
        {
            struct Bone
            {
                bool                 armed = false;
                std::optional<float> prevHeight;
            };
            std::vector<Bone> bones;
        };
        struct AttackTurn
        {
            std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> autoAimTarget;
            float yawVelocity = 0.0f;
        };

    private:
        void OnLockOnEngaged() const override;
        // NOTE: 使うモーションのステートへ移ったら true
        bool UseSelectedPouchItem() const;
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> FindNearestLockOnTarget() const;
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> ResolveAttackTarget(AttackTurn& turn) const;

    protected:
        // NOTE: 派生ステートに Context / Status の部品を渡すサンドボックスパターンの窓口
        [[nodiscard]] State::IStatusEventSubject&            StatusEvent     () const { return Status().Subject                 (); }
        [[nodiscard]] GamePlay::Ui::NpcChatting &            NpcChattingUi   () const { return Context().NpcChattingUi          (); }
        [[nodiscard]] glm::vec3                              FeatStepPos     () const { return Context().PlayerAvatarFeatStepPos(); }
        [[nodiscard]] GamePlay::PlayerAvatar::WakeUpArea   & WakeUpArea      () const { return Context().WakeUpArea             (); }
        [[nodiscard]] PlayerAttackArea& NormalAttackArea   () const { return Context().NormalAttackArea   (); }
        [[nodiscard]] PlayerAttackArea& DashAttackArea     () const { return Context().DashAttackArea     (); }
        [[nodiscard]] GamePlay::PlayerAvatar::LockOnDetectionArea& LockOnDetectionArea() const { return Context().LockOnDetectionArea(); }
        [[nodiscard]] NanamiEngine::Module::Component::ParticleSystem& SuccessAvoidRollingParticle() const { return Context().SuccessAvoidRollingParticle(); }

        void TryEmitFootstep(FootstepLatch& latch, const std::vector<FIELD(NanamiEngine::Module::Asset::SoundFile)>& footstepSounds) const;
        void PlayRandomSe(const std::vector<FIELD(NanamiEngine::Module::Asset::SoundFile)>& sounds, const glm::vec3& position) const;
        void PlayAttackSe(bool isHit) const;
        // NOTE: 専用の空振り／ヒット音を鳴らす。未設定の側は共通の音で代替する
        void PlayAttackSe(bool isHit, const FIELD(NanamiEngine::Module::Asset::SoundFile)& whiffSound, const FIELD(NanamiEngine::Module::Asset::SoundFile)& hitSound) const;
        void ResetMoveSpeedFromVelocity(MoveSpeedRamp& ramp) const;
        void LungeForward(float speed) const;
        // NOTE: 再生中の移動系クリップのブレンド率の合計 [0,1]。AnimationTree が無ければ 1
        [[nodiscard]] float LocomotionBlendRate() const;
        void MoveForward(MoveSpeedRamp& ramp, StatusParameter::MoveSpeed maxSpeed, float accelerationTime_secs, float decelerationTime_secs) const;
        bool UpdateItemPouchInput() const;
        [[nodiscard]] Damage::PhysicsPower BuffedAttackPower(Damage::PhysicsPower base) const;
        bool UpdateTransitions() const;
        // NOTE: 攻撃ボタンの押下。溜められるなら構えて待ち、離すと通常攻撃・押し続けると溜めになる
        void VisitNormalAttackPress(ISwordManAvatarTransitionVisitor& visitor) const;
        void RotateTowardsAttackTarget(AttackTurn& turn, float smoothTime_secs, float maxRotateSpeed) const;
        void DealDamageText(PlayerAttackArea& attackArea, Damage::PhysicsPower power) const;
        // NOTE: 攻撃の演出を出し、オンラインなら他のピアにも出させる。rotation / scale が無ければプレハブのまま
        void SpawnAttackParticle(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab, const glm::vec3& position,
                                 const std::optional<glm::quat>& rotation = std::nullopt, std::optional<float> scale = std::nullopt) const;
        void ShakeHitTargets(PlayerAttackArea& attackArea, const HitFeelParam& hitFeel) const;
        // NOTE: 弾かれたら AttackedShocked へ遷移する
        bool TryBlockAttackByWall(PlayerAttackArea& attackArea) const;
    };
}
