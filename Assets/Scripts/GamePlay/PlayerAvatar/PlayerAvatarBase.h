#pragma once
#include <utility>

#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/Animator/Animator.h>
#include <Engine/Module/Component/ModelRenderer/ModelRenderer.h>
#include <Engine/Module/LifeCycleCallback/FixedUpdate/IFixedUpdatable.h>
#include <Engine/Module/Network/Object/Component/Engine_Network_NetworkComponent.h>
#include <Engine/Module/Physics/Component/Collider/Engine_Physics_ICollider.h>
#include <Engine/Module/Physics/Component/RigidBody/Engine_Physics_RigidBody.h>
#include "Scripts/Core/Game/Damage/Game_Damage_IDamage.h"
#include "Scripts/Core/Game/Npc/Enemy/ITakableEnemyAttack/ITakableEnemyAttack.h"
#include "Scripts/Core/Game/PlayerAvatar/IPlayerAvatar.h"
#include "Scripts/Core/Game/PlayerAvatar/StateMachine/PlayerAvatarStateMachineBase.h"
#include "Scripts/Core/Game/PlayerAvatar/State/Transition/PlayerAvatarStateTransition.h"
#include "Scripts/Core/Game/PlayerAvatar/RequireType/RequireType.h"
#include "Scripts/Core/Game/PlayerAvatar/Status/PlayerAvatarStatus.h"
#include "Scripts/Core/Game/PlayerAvatar/Quest/PlayerAvatar_ITakeableQuest.h"
#include "Scripts/Core/Game/PlayerAvatar/Quest/PlayerAvatar_QuestJournal.h"
#include "Scripts/GamePlay/Ui/NpcChatting/Ui_NpcChatting.h"
#include "Scripts/GamePlay/PlayerAvatar/InteractableArea/InteractableArea.h"
#include "Scripts/GamePlay/PlayerAvatar/WakeUpArea/WakeUpArea.h"
#include "Scripts/Core/Game/PlayerAvatar/Wakeable/IPlayerWakeable.h"
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Packages/Cinemachine/VirtualCamera/Behaviour/IVirtualCameraTarget.h>
#include <Packages/ControlLock/ControlLock.h>

namespace GamePlay::PlayerAvatar
{
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    class PlayerAvatarBase : public NanamiEngine::Module::Network::NetworkComponent,
                             public NanamiEngine::Module::LifeCycleCallback::IAwakable,
                             public NanamiEngine::Module::LifeCycleCallback::IUpdatable,
                             public NanamiEngine::Module::LifeCycleCallback::IFixedUpdatable,
                             public GameCore::IPlayerAvatar,
                             public GameCore::Npc::Enemy::ITakableEnemyAttack,
                             public GameCore::PlayerAvatar::IPlayerWakeable,
                             public NanamiEngine::CineMachine::IVirtualCameraTarget
    {
        using Animator     = GameCore::PlayerAvatar::RequireType::Animator    <TraitsT>;
        using StateMachine = GameCore::PlayerAvatar::RequireType::StateMachine<TraitsT>;
        using State        = GameCore::PlayerAvatar::RequireType::State       <TraitsT>;
        using Status       = GameCore::PlayerAvatar::RequireType::Status      <TraitsT>;
        using InputAction  = GameCore::PlayerAvatar::RequireType::InputAction <TraitsT>;
        using CameraGroup  = GameCore::PlayerAvatar::RequireType::CameraGroup <TraitsT>;
        
    public:
        virtual ~PlayerAvatarBase() override;
        void Init(std::shared_ptr<Status      > status      ,
                  std::unique_ptr<StateMachine> stateMachine,
                  std::shared_ptr<InputAction > inputAction ,
                  const std::weak_ptr<CameraGroup>& cameraGroup,
                  bool isOwner);

        [[nodiscard]] bool IsOwner() const override { return isOwner_; }
        [[nodiscard]] GameCore::PlayerAvatar::IPlayerAvatarEventSceneStateMachine& GetEventSceneStateMachine() const override { return *stateMachine_; }
        [[nodiscard]] const StateMachine& GetStateMachine() const { return *stateMachine_; }
        [[nodiscard]] const InputAction& GetInputAction() const { return *inputAction_; }
        [[nodiscard]] NanamiEngine::Module::Component::RigidBody& RigidBody() const override { return *rigidBody_.lock(); }
        [[nodiscard]] NanamiEngine::Module::GameObject::Transform& PlayerTransform() const override { return Transform(); }
        [[nodiscard]] Status& PlayerStatus() const override { return *status_; }
        void SaveStatus() override;

        void BindQuestJournal();
        [[nodiscard]] bool IsAcceptingControl() const override;
        [[nodiscard]] std::weak_ptr<CameraGroup> AvatarCameraGroup() const { return cameraGroup_; }

    private:
        void OnAwake                 () override;
        void OnUpdate                () override;
        void NetworkedTick           () override;
        void OnFixedUpdate           () override;
        void OnDestroy               () override;
        void BasedOnDrawgui          () override;
        void SubscribeStateToAnimator();
        void ApplyControlLock(bool canRelease);
        void OnTakeDamage(std::unique_ptr<GameCore::IDamage> context) override
        {
            status_->AddOnDamageStack(std::move(context));
        }
        void ApplySyncState(uint8_t stateValue) override;

        [[nodiscard]] Ui::NpcChatting            & NpcChattingUi   () const override { return *chattingUi_.get(); }
        [[nodiscard]] PlayerAvatar::InteractableArea& InteractableArea   () const override;
        [[nodiscard]] PlayerAvatar::WakeUpArea   & WakeUpArea      () const override;
        [[nodiscard]] const glm::vec3            & FeatStepPosition() const override;

        void OnEnterWakeUpRange() override {}
        void OnExitWakeUpRange () override {}
        void RequestWakeUp     () override;
        [[nodiscard]] bool IsDowned() const override { return status_->IsDowned(); }
        [[nodiscard]] const NanamiEngine::Module::GameObject::Transform& WakeableTransform() const override { return Transform(); }
        // NOTE: ModelRendererは物理ステップ間を補間した位置に描くので、Transformを追うとカメラとモデルがずれてカクつく
        [[nodiscard]] glm::vec3 CameraTargetPosition() const override;

        std::weak_ptr<NanamiEngine::Module::Component::Animator> animatorComponent_;
        std::weak_ptr<NanamiEngine::Module::Component::ModelRenderer> modelRenderer_;

        std::unique_ptr<Animator          > animator_     = nullptr;
        std::unique_ptr<StateMachine      > stateMachine_ = nullptr;
        std::shared_ptr<State             > animatedState_ = nullptr;
        std::shared_ptr<Status            > status_       = nullptr;
        std::shared_ptr<InputAction       > inputAction_  = nullptr;
        std::weak_ptr  <CameraGroup       > cameraGroup_;
        std::weak_ptr  <NanamiEngine::Module::Component::RigidBody> rigidBody_  ;
        bool isOwner_ = false;
        [[serialize(0)]] FIELD(Ui::NpcChatting) chattingUi_;
        [[serialize(3)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) featStep_;
        [[serialize(4)]] FIELD(PlayerAvatar::InteractableArea) interactableArea_;
        [[serialize(4)]] FIELD(PlayerAvatar::WakeUpArea) wakeUpArea_;

#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            if (version <= 1)
                archive(cereal::base_class<ComponentBase>(this));
            else if (version >= 2)
                archive(cereal::base_class<NetworkComponent>(this));
            archive(CEREAL_NVP(chattingUi_));
            archive(CEREAL_NVP(featStep_));
            archive(CEREAL_NVP(interactableArea_));
            archive(CEREAL_NVP(wakeUpArea_));
        }
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            if (version <= 1)
                archive(cereal::base_class<ComponentBase>(this));
            else if (version >= 2)
                archive(cereal::base_class<NetworkComponent>(this));
            if (version >= 1) archive(CEREAL_NVP(chattingUi_));
            if (version >= 3) archive(CEREAL_NVP(featStep_));
            if (version >= 4) archive(CEREAL_NVP(interactableArea_));
            if (version >= 4) archive(CEREAL_NVP(wakeUpArea_));
        }
#pragma endregion
    };
    
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    PlayerAvatarBase<TraitsT>::~PlayerAvatarBase()
    {
        
    }
    
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::Init(
        std::shared_ptr<Status      > status,
        std::unique_ptr<StateMachine> stateMachine,
        std::shared_ptr<InputAction > inputAction,
        const std::weak_ptr<CameraGroup>& cameraGroup,
        const bool isOwner)
    {
        isOwner_       = isOwner;
        modelRenderer_ = RequireComponent<NanamiEngine::Module::Component::ModelRenderer>();
        PlayerAvatars_().push_back(Components().Catch<IPlayerAvatar>());
        
        animatorComponent_ = RequireComponent<NanamiEngine::Module::Component::Animator>();
        rigidBody_         = Components().Catch<NanamiEngine::Module::Component::RigidBody>();
        
        status_       = std::move(status      );
        RegisterSyncObject(status_);
        inputAction_  = std::move(inputAction );
        stateMachine_ = std::move(stateMachine);
        animator_     = std::make_unique<Animator>(animatorComponent_);
        cameraGroup_  = cameraGroup;
        if (!cameraGroup_.expired())
            cameraGroup_.lock()->Init(Entity().lock());
        SubscribeStateToAnimator();
        status_->Init();
    }
    
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::OnAwake()
    {
        
    }
    
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::OnUpdate()
    {
        inputAction_ ->OnUpdate();
        ApplyControlLock(true);
        stateMachine_->OnUpdate();
        status_      ->OnUpdate();
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::ApplyControlLock(const bool canRelease)
    {
        if (!isOwner_)
            return;

        stateMachine_->ApplyControlLock(NanamiEngine::ControlLock::Service::Instance().IsLocked(), canRelease);
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::NetworkedTick()
    {
        stateMachine_->NetworkTick(GetNetworkObjectId(), HasStateAuthority());
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::OnFixedUpdate()
    {
        ApplyControlLock(false);
        stateMachine_->OnFixedUpdate();
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::OnDestroy()
    {
        const auto ownPtr = Components().Catch<IPlayerAvatar>().lock();
            auto& playerAvatars = PlayerAvatars_();
            playerAvatars.erase(
                std::remove_if(playerAvatars.begin(), playerAvatars.end(),
                    [&](const std::weak_ptr<IPlayerAvatar>& weak)
                    {
                        return !weak.expired() && weak.lock() == ownPtr;
                    }),
                playerAvatars.end()
            );
    }
    
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::SubscribeStateToAnimator()
    {
        stateMachine_->CurrentState()
            .Subscribe([this](const std::shared_ptr<State>& state)
            {
                animatedState_ = state;
                animator_->ChangeAnimation(state->AnimationType());
            }).AddTo(this);

        // NOTE: 負傷で見た目だけ変わるStateがあるので、State が変わらなくても貼り直す
        const auto reapply = [this](NanamiEngine::R4::Unit)
        {
            if (animatedState_)
                animator_->ChangeAnimation(animatedState_->AnimationType());
        };
        status_->OnBecomeInjured     ().Subscribe(reapply).AddTo(this);
        status_->OnRecoverFromInjured().Subscribe(reapply).AddTo(this);
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::ApplySyncState(uint8_t stateValue)
    {
        stateMachine_->ApplySyncState(stateValue);
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::SaveStatus()
    {
        // NOTE: 力尽きたまま保存すると、次に生成した瞬間から倒れている。ゲームオーバー後は出発前の保存から始め直す
        if (status_->IsDeath())
            return;

        // NOTE: 所持金とクエスト記録は同時に保存する。間で落ちたら報酬が消える側に倒す
        GameCore::PlayerAvatar::Quest::QuestJournal::Instance().Save();
        GameCore::PlayerAvatar::SaveStatus<Status, TraitsT>(status_);
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::BindQuestJournal()
    {
        auto& journal = GameCore::PlayerAvatar::Quest::QuestJournal::Instance();
        journal.Reload();
        journal.Adopt(status_->Quest().ReleaseLegacyQuests());
        journal.OnRewarded()
            .Subscribe([this](const GameCore::Reward::Rewards& rewards)
            {
                GameCore::Reward::RewardList::GrantToLocalPlayer(rewards, status_->Wallet());
            }).AddTo(this);
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    bool PlayerAvatarBase<TraitsT>::IsAcceptingControl() const
    {
        const auto state = stateMachine_ ? stateMachine_->CurrentStateValue() : nullptr;
        return state && state->ControlAcceptance() == GameCore::PlayerAvatar::PlayerAvatarControlAcceptance::Accept;
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::BasedOnDrawgui()
    {
        if (animator_)
            animator_->OnDrawGui();
        if (stateMachine_)
            stateMachine_->OnDrawGui();
        if (status_ && ImGui::TreeNode("Status"))
        {
            status_->OnDrawGui();
            ImGui::TreePop();
            ImGui::Spacing();
        }
    }
    
    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    InteractableArea& PlayerAvatarBase<TraitsT>::InteractableArea() const
    {
        if (!interactableArea_)
            throw std::exception("not found InteractableArea");

        return *interactableArea_.get();
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    WakeUpArea& PlayerAvatarBase<TraitsT>::WakeUpArea() const
    {
        if (!wakeUpArea_)
            throw std::exception("not found WakeUpArea");

        return *wakeUpArea_.get();
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    void PlayerAvatarBase<TraitsT>::RequestWakeUp()
    {
        GameCore::Network::WakeUpPlayerRpc::Send(GetNetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable);
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    glm::vec3 PlayerAvatarBase<TraitsT>::CameraTargetPosition() const
    {
        if (const auto modelRenderer = modelRenderer_.lock())
            return modelRenderer->RenderWorldPos();
        return Transform().GetWorldPos();
    }

    template <GameCore::PlayerAvatar::RequireType::Traits TraitsT>
    const glm::vec3& PlayerAvatarBase<TraitsT>::FeatStepPosition() const
    {
        if (!featStep_)
            throw std::exception("not found featStepPosition");

        return featStep_->Transform().GetWorldPos();
    }

// NOTE: PlayerAvatarBase<Traits>をcerealに登録するマクロ
// NOTE: PLAYER_AVATAR_BASE_CLASS_VERSION はヘッダ、REGISTER_PLAYER_AVATAR_BASE は .cpp に書く
#define PLAYER_AVATAR_BASE_CLASS_VERSION(TraitsType)                             \
CEREAL_CLASS_VERSION(                                                            \
GamePlay::PlayerAvatar::PlayerAvatarBase<GameCore::PlayerAvatar::TraitsType>, 4)

#define REGISTER_PLAYER_AVATAR_BASE(TraitsType)                                  \
NANAMI_REGISTER_TYPE(                                                            \
GamePlay::PlayerAvatar::PlayerAvatarBase<GameCore::PlayerAvatar::TraitsType>,    \
NanamiEngine::Module::Component::ComponentBase)
}