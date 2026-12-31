#include "SwordManAvatarStateBase.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>
#include <string_view>
#include <utility>
#include <vector>

#include <Engine/Core/Application/Configuration/ApplicationConfiguration.h>
#include <Engine/Core/Application/Configuration/Physics/ApplicationConfiguration_Physics.h>
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/AnimationTree/AnimationTree.h>
#include <Engine/Module/AnimationTree/Node/ClipNode/AnimationClipNode.h>
#include <Engine/Module/Component/Animator/Animator.h>
#include <Engine/Module/Component/BoneSync/BoneSync.h>
#include <Engine/Module/Physics/Engine_Physics_Physics.h>
#include <Engine/Module/Physics/Component/Collider/Engine_Physics_ICollider.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include <Packages/Cinemachine/Brain/CinemachineCameraBrain.h>
#include "Data/PlayerAvatar/Resource/Data_SwordManAvatarResource.h"
#include "Scripts/GamePlay/Item/GamePlay_ItemUseCue.h"
#include "Scripts/GamePlay/PlayerAvatar/InteractableArea/InteractableArea.h"
#include "Scripts/GamePlay/PlayerAvatar/HitShakeReceiver/PlayerHitShakeReceiver.h"
#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include "Scripts/GamePlay/Spawn/GamePlay_PrefabSpawner.h"
#include "Scripts/GamePlay/Ui/DealDamageTextBillBoard/UI_DealDamageTextBillBoard.h"
#include "Scripts/Core/Game/Npc/Friendly/IFriendlyNpc.h"
#include "Scripts/Core/Game/PlayerAvatar/Interactable/IPlayerInteractable.h"
#include "Scripts/Core/Game/PlayerAvatar/Input/PlayerAvatarInput_void.h"
#include "Scripts/Core/Game/PlayerAvatar/LockOnTarget/ILockOnTarget.h"
#include "Scripts/Core/Game/PlayerAvatar/LockOnTarget/PlayerAvatarLockOn.h"

namespace
{
    // NOTE: 火花を衝突面からどれだけ手前に置くか
    constexpr float WALL_BLOCK_PARTICLE_SURFACE_OFFSET = 5.0f;

    float SmoothDampAngle(
        const float current,
        const float target,
        float& velocity,
        const float smoothTime_secs, 
        const float maxSpeed,
        const float deltaTime)
    {
        const float wrappedTarget = current + std::remainder(target - current, 2.0f * std::numbers::pi_v<float>);

        const float smoothTime = (std::max)(smoothTime_secs, 0.0001f);
        const float omega = 2.0f / smoothTime;
        const float x = omega * deltaTime;
        const float decay = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);

        const float maxChange = maxSpeed * smoothTime;
        const float change = std::clamp(current - wrappedTarget, -maxChange, maxChange);
        const float clampedTarget = current - change;

        const float temp = (velocity + omega * change) * deltaTime;
        velocity = (velocity - omega * temp) * decay;
        float result = clampedTarget + (change + temp) * decay;

        if ((wrappedTarget - current > 0.0f) == (result > wrappedTarget))
        {
            result = wrappedTarget;
            velocity = 0.0f;
        }
        return result;
    }

    constexpr std::string_view LOCOMOTION_CLIP_NAMES[] = { "Idle", "Walk", "Run", "InjuredWalk", "InjuredRun", "Jump", "Fall" };
}

namespace GameCore::PlayerAvatar::SwordMan
{
    SwordManAvatarStateBase::SwordManAvatarStateBase(const SwordManAvatarStateArgs& args)
        : PlayerAvatarStateBase(args)
    {
    }

    void SwordManAvatarStateBase::TryEmitFootstep(FootstepLatch& latch, const std::vector<FIELD(NanamiEngine::Module::Asset::SoundFile)>& footstepSounds) const
    {
        if (!Resources().HasFootstepParticlePrefab() && footstepSounds.empty())
            return;

        const auto boneSync = Player().Components().Catch<NanamiEngine::Module::Component::BoneSync>().lock();
        if (!boneSync)
            return;

        const auto& boneNames = Resources().FootstepBoneNames();
        if (latch.bones.size() != boneNames.size())
            latch.bones.assign(boneNames.size(), {});

        const glm::vec3 featStepPos   = FeatStepPos();
        const float     contactHeight = Resources().FootstepContactHeight();

        for (size_t boneIndex = 0; boneIndex < boneNames.size(); ++boneIndex)
        {
            const auto bonePose = boneSync->GetBoneWorldPose(boneSync->FindBoneIndex(boneNames[boneIndex]));
            if (!bonePose)
                continue;

            auto& bone = latch.bones[boneIndex];
            const float height = bonePose->Position().y - featStepPos.y;
            const std::optional<float> prevHeight = std::exchange(bone.prevHeight, height);
            if (height > contactHeight)
            {
                bone.armed = true;
                continue;
            }
            // NOTE: 閾値を跨いだ瞬間ではなく、浮いてから降りてきて下降が止まった最下点のフレームで鳴らす
            if (!bone.armed || !prevHeight || height < *prevHeight)
                continue;

            bone.armed = false;

            const glm::vec3 stepPos(bonePose->Position().x, featStepPos.y, bonePose->Position().z);
            if (Resources().HasFootstepParticlePrefab())
                NanamiEngine::Scene::GameObject::Instantiate(Resources().FootstepParticlePrefab(), stepPos);

            PlayRandomSe(footstepSounds, stepPos);
        }
    }

    void SwordManAvatarStateBase::PlayRandomSe(const std::vector<FIELD(NanamiEngine::Module::Asset::SoundFile)>& sounds, const glm::vec3& position) const
    {
        if (sounds.empty())
            return;

        static std::mt19937 seRng{ std::random_device{}() };
        std::uniform_int_distribution<size_t> pick(0, sounds.size() - 1);
        if (const auto sound = sounds[pick(seRng)].get())
            GamePlay::Sound::SoundPlayer::PlaySe(*sound, position);
    }

    void SwordManAvatarStateBase::PlayAttackSe(const bool isHit) const
    {
        const bool playsHitSound = isHit && Resources().HasAttackHitSound();
        const NanamiEngine::Module::Asset::SoundFile& sound = playsHitSound ? Resources().AttackHitSound() : Resources().AttackWhiffSound();
        GamePlay::Sound::SoundPlayer::PlaySe(sound, Transform().GetWorldPos());
    }

    void SwordManAvatarStateBase::PlayAttackSe(const bool isHit, const FIELD(NanamiEngine::Module::Asset::SoundFile)& whiffSound, const FIELD(NanamiEngine::Module::Asset::SoundFile)& hitSound) const
    {
        if (const auto sound = (isHit ? hitSound : whiffSound).get())
        {
            GamePlay::Sound::SoundPlayer::PlaySe(*sound, Transform().GetWorldPos());
            return;
        }
        PlayAttackSe(isHit);
    }

    void SwordManAvatarStateBase::LungeForward(const float speed) const
    {
        const glm::vec3 forward = glm::normalize(glm::vec3(Transform().GetWorldRot() * glm::vec3(0.0f, 0.0f, -1.0f)));
        const glm::vec3 lunge = Actions().LimitToWalkableSlope(glm::vec3(forward.x, 0.0f, forward.z) * speed);
        RigidBody().SetLinearVelocity(lunge + glm::vec3(0.0f, RigidBody().LinearVelocity().y, 0.0f));
    }

    void SwordManAvatarStateBase::ResetMoveSpeedFromVelocity(MoveSpeedRamp& ramp) const
    {
        const glm::vec3 velocity = RigidBody().LinearVelocity();
        ramp.current           = StatusParameter::MoveSpeed(glm::length(glm::vec2(velocity.x, velocity.z)));
        ramp.decelerationStart = ramp.current;
    }

    float SwordManAvatarStateBase::LocomotionBlendRate() const
    {
        const auto* tree = Animator().GetAnimationTree();
        if (!tree || tree->CurrentNodes().empty())
            return 1.0f;

        float blendRate = 0.0f;
        for (const auto& node : tree->CurrentNodes())
        {
            const auto* clip = dynamic_cast<const NanamiEngine::Module::AnimationTree::AnimationClipNode*>(node.get());
            if (clip && std::ranges::find(LOCOMOTION_CLIP_NAMES, clip->Name()) != std::ranges::end(LOCOMOTION_CLIP_NAMES))
                blendRate += clip->GetBlendRate();
        }
        return std::clamp(blendRate, 0.0f, 1.0f);
    }

    void SwordManAvatarStateBase::MoveForward(MoveSpeedRamp& ramp, const StatusParameter::MoveSpeed maxSpeed, const float accelerationTime_secs, const float decelerationTime_secs) const
    {
        const float fixedDeltaTime = 1.0f / static_cast<float>(NanamiEngine::Core::Application::Configuration::PhysicsConfiguration::GetFixedUpdateRate());
        if (ramp.current < maxSpeed)
        {
            ramp.current = accelerationTime_secs <= 0.0f
                ? maxSpeed
                : (std::min)(ramp.current + maxSpeed / accelerationTime_secs * fixedDeltaTime, maxSpeed);
            // NOTE: exit time 待ちやブレンド中で攻撃などのクリップが残っている間は、移動クリップの重みの分しか速度を出さない
            ramp.current = (std::min)(ramp.current, maxSpeed * LocomotionBlendRate());
        }
        else if (ramp.current > maxSpeed)
        {
            ramp.current = decelerationTime_secs <= 0.0f
                ? maxSpeed
                : (std::max)(ramp.current - (ramp.decelerationStart - maxSpeed) / decelerationTime_secs * fixedDeltaTime, maxSpeed);
        }

        const auto inputMove = Input().Move().ReadValue();
        Actions().MoveForward(ramp.current * glm::vec3(inputMove.x, 0.0f, inputMove.y), Status().GetMoveRotateSpeed());
    }

    void SwordManAvatarStateBase::DealDamageText(PlayerAttackArea& attackArea, const Damage::PhysicsPower power) const
    {
        NanamiEngine::Module::Physics::LayerMask mask = NanamiEngine::Module::Physics::CreateLayerMask();
        NanamiEngine::Module::Physics::AddLayer(mask, NanamiEngine::Module::Physics::Layer::Default);

        for (const auto& attackTarget : attackArea.Targets())
        {
            // NOTE: 村人は驚くだけでダメージは受けない
            if (!attackTarget.GameObject().Components().Catch<GameCore::Npc::IFriendlyNpc>().expired())
                continue;

            const auto origin    = Transform().GetWorldPos();
            const auto targetPos = attackTarget.GameObject().Transform().GetWorldPos();
            const auto direction = targetPos - origin;

            const auto raycastHit = NanamiEngine::Module::Physics::Raycast(
                                            origin,
                                            direction,
                                            glm::length(direction),
                                            mask);

            const auto textPos = raycastHit.Hit() ? raycastHit.Position() : targetPos;
            GamePlay::Ui::SpawnDealDamageTextSynced(Resources().DealDamageTextBillBoardPrefab(), textPos, power.Value(), Player());
        }
    }

    void SwordManAvatarStateBase::SpawnAttackParticle(NanamiEngine::Module::Asset::PrefabGameObjectFile& prefab, const glm::vec3& position,
                                                      const std::optional<glm::quat>& rotation, const std::optional<float> scale) const
    {
        GamePlay::Spawn::SpawnOrientedPrefabSynced(prefab, position, rotation, scale, Player());
    }

    void SwordManAvatarStateBase::ShakeHitTargets(PlayerAttackArea& attackArea, const HitFeelParam& hitFeel) const
    {
        if (hitFeel.TargetShakeAmplitude() <= 0.0f || hitFeel.TargetShakeDuration_secs() <= 0.0f)
            return;

        const glm::vec3 origin = Transform().GetWorldPos();
        for (const auto& attackTarget : attackArea.Targets())
        {
            const auto shakeReceiver = attackTarget.GameObject().Components().Catch<GamePlay::PlayerAvatar::PlayerHitShakeReceiver>().lock();
            if (!shakeReceiver)
                continue;

            const glm::vec3 toTarget = attackTarget.GameObject().Transform().GetWorldPos() - origin;
            glm::vec3 direction = glm::vec3(toTarget.x, 0.0f, toTarget.z);
            direction = glm::length(direction) > 0.0001f
                ? glm::normalize(direction)
                : glm::normalize(glm::vec3(Transform().GetWorldRot() * glm::vec3(0.0f, 0.0f, -1.0f)));

            shakeReceiver->Play(direction, hitFeel.TargetShakeAmplitude(), hitFeel.TargetShakeDuration_secs());
        }
    }

    bool SwordManAvatarStateBase::TryBlockAttackByWall(PlayerAttackArea& attackArea) const
    {
        const glm::vec3 playerPos     = Transform().GetWorldPos();
        const glm::vec3 attackAreaPos = attackArea.Transform().GetWorldPos();
        // NOTE: 斜めだと頭上の出っ張りを拾うので、武器の高さで水平に飛ばす
        const glm::vec3 origin(playerPos.x, attackAreaPos.y, playerPos.z);
        const glm::vec3 direction(attackAreaPos.x - playerPos.x, 0.0f, attackAreaPos.z - playerPos.z);

        const float reach = glm::length(direction);
        if (reach <= 0.0f)
            return false;

        NanamiEngine::Module::Physics::LayerMask mask = NanamiEngine::Module::Physics::CreateLayerMask();
        NanamiEngine::Module::Physics::AddLayer(mask, NanamiEngine::Module::Physics::Layer::Default);

        const auto raycastHit = NanamiEngine::Module::Physics::Raycast(origin, direction, reach, mask);
        if (!raycastHit.Hit())
            return false;

        // NOTE: 壁にめり込んで隠れないよう、衝突面から自機側へ少し戻す。面の法線は裏返っていることがある
        const glm::vec3 blockPos = raycastHit.Position() - direction / reach * WALL_BLOCK_PARTICLE_SURFACE_OFFSET;

        if (Resources().HasAttackBlockedParticlePrefab())
            SpawnAttackParticle(Resources().AttackBlockedParticlePrefab(), blockPos);

        PlayRandomSe(Resources().AttackBlockedSounds(), blockPos);

        OnChangeState(SwordManAvatarStateType::AttackedShocked);
        return true;
    }

    bool SwordManAvatarStateBase::UpdateItemPouchInput() const
    {
        auto& pouch = Status().Pouch();

        if (Input().CycleItemNext().IsPressed())
            pouch.Cycle(1);
        if (Input().CycleItemPrev().IsPressed())
            pouch.Cycle(-1);
        return Input().UseItem().IsPressed() && UseSelectedPouchItem();
    }

    bool SwordManAvatarStateBase::UseSelectedPouchItem() const
    {
        auto& pouch = Status().Pouch();
        const auto item = pouch.SelectedUsableItem();
        if (!item)
            return false;

        switch (item->UseMotion())
        {
        case Item::ItemUseMotion::Drink: pouch.SetPendingUse(item); OnChangeState(SwordManAvatarStateType::UseItemDrink); return true;
        case Item::ItemUseMotion::Eat:   pouch.SetPendingUse(item); OnChangeState(SwordManAvatarStateType::UseItemEat);   return true;
        case Item::ItemUseMotion::Place: pouch.SetPendingUse(item); OnChangeState(SwordManAvatarStateType::UseItemPlace); return true;
        case Item::ItemUseMotion::Instant:
            break;
        }

        const auto user = Context().PlayerAvatarObject();
        if (const auto used = pouch.UseSelected(Status(), user))
            GamePlay::Item::PlayItemUseCue(*used, user);
        return false;
    }

    Damage::PhysicsPower SwordManAvatarStateBase::BuffedAttackPower(const Damage::PhysicsPower base) const
    {
        const float rate = Status().AttackPowerRate();
        if (rate == 1.0f)
            return base;
        return base.WithValue(Damage::DamageAmount(static_cast<int>(static_cast<float>(base.Value().AsPrimitive()) * rate)));
    }

    void SwordManAvatarStateBase::OnLockOnEngaged() const
    {
        StatusEvent().InvokeOnLockOn();
    }

    namespace
    {
        class SwordManTransitionExecutor final : public PlayerAvatarTransitionExecutorBase<ISwordManAvatarTransitionVisitor>
        {
        public:
            SwordManTransitionExecutor(
                const SwordManAvatarInputAction& input,
                const std::function<void(SwordManAvatarStateType)>& onChangeState)
                : PlayerAvatarTransitionExecutorBase(onChangeState)
                , input_(input)
            {
            }

        private:
            [[nodiscard]] bool IsTriggered(const SwordManAvatarInput input, const PlayerAvatarInputPhase phase) const override
            {
                switch (input)
                {
                case SwordManAvatarInput::Move:         return IsInputInPhase(input_.Move(),         phase);
                case SwordManAvatarInput::Run:          return IsInputInPhase(input_.Run(),          phase);
                case SwordManAvatarInput::Jump:         return IsInputInPhase(input_.Jump(),         phase);
                case SwordManAvatarInput::AvoidRolling: return IsInputInPhase(input_.AvoidRolling(), phase);
                case SwordManAvatarInput::NormalAttack: return IsInputInPhase(input_.NormalAttack(), phase);
                case SwordManAvatarInput::DashAttack:   return IsInputInPhase(input_.DashAttack(),   phase);
                case SwordManAvatarInput::Chat:         return IsInputInPhase(input_.Chat(),         phase);
                }
                return false;
            }

            const SwordManAvatarInputAction& input_;
        };
    }

    bool SwordManAvatarStateBase::UpdateTransitions() const
    {
        SwordManTransitionExecutor executor(Input(), OnChangeStateCallback());
        VisitTransitions(executor);
        return executor.HasChanged();
    }

    void SwordManAvatarStateBase::VisitNormalAttackPress(ISwordManAvatarTransitionVisitor& visitor) const
    {
        // NOTE: ジャスト回避直後の受付中はカウンターが溜め・コンボより優先
        const bool canCounter = Status().CanCounter();
        const bool canCharge = !canCounter && Status().CanChargeAttack();
        visitor.OnInput(SwordManAvatarStateType::CounterAttack, SwordManAvatarInput::NormalAttack, PlayerAvatarInputPhase::Pressed, canCounter);
        visitor.OnInput(SwordManAvatarStateType::ChargeAttackCharging, SwordManAvatarInput::NormalAttack, PlayerAvatarInputPhase::Pressed, canCharge);
        visitor.OnInput(SwordManAvatarStateType::NormalAttack, SwordManAvatarInput::NormalAttack, PlayerAvatarInputPhase::Pressed, !canCounter && !canCharge);
    }

    void SwordManAvatarStateBase::RotateTowardsAttackTarget(AttackTurn& turn, const float smoothTime_secs, const float maxRotateSpeed) const
    {
        const auto target = ResolveAttackTarget(turn);
        if (!target)
        {
            turn.yawVelocity = 0.0f;
            return;
        }

        // NOTE: 部位グループの Transform は本体の原点にあるので、狙う点へ向く
        const glm::vec3 toTarget = ILockOnTarget::PositionOf(*target) - Transform().GetWorldPos();
        if (toTarget.x * toTarget.x + toTarget.z * toTarget.z < 0.0001f)
            return;

        const glm::quat currentRot = Transform().GetWorldRot();
        const glm::vec3 forward = currentRot * glm::vec3(0.0f, 0.0f, -1.0f);
        const float currentYaw = std::atan2(-forward.x, -forward.z);
        const float targetYaw  = std::atan2(-toTarget.x, -toTarget.z);
        const float newYaw = SmoothDampAngle(currentYaw, targetYaw, turn.yawVelocity, smoothTime_secs, maxRotateSpeed, NanamiEngine::Time::DeltaTime());

        Transform().SetWorldRot(glm::angleAxis(newYaw - currentYaw, glm::vec3(0.0f, 1.0f, 0.0f)) * currentRot);
    }

    std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> SwordManAvatarStateBase::ResolveAttackTarget(AttackTurn& turn) const
    {
        if (ExpiredCamera())
            return nullptr;

        if (CameraGroup().IsLockedOn())
            return CameraGroup().LockOnTarget().lock();

        auto target = turn.autoAimTarget.lock();
        if (!target)
        {
            target = FindNearestLockOnTarget();
            turn.autoAimTarget = target;
        }
        return target;
    }

    std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> SwordManAvatarStateBase::FindNearestLockOnTarget() const
    {
        return LockOnControl().FindNearestTarget(Transform().GetWorldPos());
    }
}
