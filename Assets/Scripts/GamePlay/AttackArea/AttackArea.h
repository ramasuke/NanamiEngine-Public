#pragma once
#include <algorithm>
#include <vector>
#include <memory>

#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Network/Engine_Network_NetworkRunner.h>
#include <Engine/Module/Network/Object/Component/Engine_Network_NetworkComponent.h>
#include <Engine/Module/Network/Object/Component/GameObject/Engine_Network_NetworkGameObject.h>
#include <Engine/Module/Physics/Engine_Physics_Physics.h>
#include <Engine/Module/Physics/Component/Collider/Engine_Physics_ColliderBase.h>
#include <Engine/Module/Physics/ContactCallback/SensorEnterable/Engine_Physics_ISensorEnterable.h>
#include <Engine/Module/Physics/ContactCallback/SensorExitable/Engine_Physics_ISensorExitable.h>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_Physics.h"
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_PhysicsPower.h"

namespace GameCore
{
    struct IDamage;
}

namespace GamePlay
{
    // NOTE: センサーコライダーに入っている AttackTargetT へダメージを与える攻撃範囲
    // NOTE: ダメージは対象をこのピアが所有しているときだけ入る。ネットワーク生成でない対象には常に入る
    template<typename AttackTargetT>
    class AttackArea : public NanamiEngine::Module::Network::NetworkComponent,
                       public NanamiEngine::Module::Physics::Callback::ISensorEnterable,
                       public NanamiEngine::Module::Physics::Callback::ISensorExitable
    {
    public:
        struct AttackTarget final
        {
            explicit AttackTarget(
                const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject,
                const std::weak_ptr<AttackTargetT>&           target,
                const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& part)
                : gameObject_(gameObject)
                , target_(target)
                , parts_{ part }
            {
            }

            [[nodiscard]] bool IsExpired() const { return gameObject_.expired() || target_.expired(); }
            [[nodiscard]] bool IsGameObject(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject) const { return gameObject_.lock() == gameObject; }
            [[nodiscard]] bool HasPart() const { return !parts_.empty(); }
            [[nodiscard]] NanamiEngine::Module::GameObject::IGameObject& GameObject() const { return *gameObject_.lock(); }
            [[nodiscard]] AttackTargetT& Target() { return *target_.lock(); }

            void AddPart(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& part)
            {
                if (std::ranges::none_of(parts_, [&](const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& p) { return p.lock() == part; }))
                    parts_.emplace_back(part);
            }

            void RemovePart(const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& part)
            {
                std::erase_if(parts_, [&](const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& p)
                {
                    const auto locked = p.lock();
                    return !locked || locked == part;
                });
            }

        private:
            std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject> gameObject_;
            std::weak_ptr<AttackTargetT>           target_;
            // NOTE: 範囲に入っている Body の GameObject。isPartOfParent_ が立った手足ごとに出入りするので、全部出た時に対象から外す
            std::vector<std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>> parts_;
        };

        virtual ~AttackArea() = default;
        void PhysicsAttack   (NanamiEngine::Module::GameObject::IGameObject& fromObject, GameCore::Damage::PhysicsPower damagePower);
        bool TryPhysicsAttack(NanamiEngine::Module::GameObject::IGameObject& fromObject, GameCore::Damage::PhysicsPower damagePower);
        [[nodiscard]] const std::vector<AttackTarget>& Targets          () const;
        [[nodiscard]] int                              AttackTargetCount() const { return static_cast<int>(attackTargets_.size()); }
        [[nodiscard]] NanamiEngine::Core::Network::NetworkObjectId   NetworkObjectId  () const { return GetNetworkObjectId(); }
        // NOTE: 被弾側判定: 対象がネットワーク上で他ピアの所有物ならダメージを適用しない
        [[nodiscard]] static bool IsDamageApplicableTarget(NanamiEngine::Module::GameObject::IGameObject& targetObject);

    protected:
        virtual void DoAttack(AttackTarget attackTarget, std::unique_ptr<GameCore::IDamage> context) = 0;
        // NOTE: 対象を他のピアが所有していてダメージを適用しなかったときに呼ばれる
        virtual void OnRemoteOwnedTarget(AttackTarget& attackTarget, NanamiEngine::Module::GameObject::IGameObject& fromObject, GameCore::Damage::PhysicsPower damagePower) {}

    private:
        void ApplyPhysicsAttack(NanamiEngine::Module::GameObject::IGameObject& fromObject, GameCore::Damage::PhysicsPower damagePower);
        void OnTriggerEnter(const NanamiEngine::Module::Physics::Manifold&, const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject) override;
        void OnTriggerExit (const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject) override;

        std::vector<AttackTarget> attackTargets_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;
        
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NetworkComponent>(this));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            if (version < 2) archive(cereal::base_class<ComponentBase>(this));
            else             archive(cereal::base_class<NetworkComponent>(this));
        }
#pragma endregion
    };

    template <typename AttackTargetT>
    void AttackArea<AttackTargetT>::ApplyPhysicsAttack(
        NanamiEngine::Module::GameObject::IGameObject& fromObject,
        const GameCore::Damage::PhysicsPower damagePower)
    {
        for (auto attackTarget : Targets())
        {
            if (!IsDamageApplicableTarget(attackTarget.GameObject()))
            {
                OnRemoteOwnedTarget(attackTarget, fromObject, damagePower);
                continue;
            }

            DoAttack(attackTarget, std::make_unique<GameCore::Damage::Physics>(
                fromObject,
                attackTarget.GameObject(),
                damagePower));
        }
    }

    template <typename AttackTargetT>
    void AttackArea<AttackTargetT>::PhysicsAttack(
        NanamiEngine::Module::GameObject::IGameObject& fromObject,
        const GameCore::Damage::PhysicsPower damagePower)
    {
        ApplyPhysicsAttack(fromObject, damagePower);
    }

    template <typename AttackTargetT>
    bool AttackArea<AttackTargetT>::IsDamageApplicableTarget(NanamiEngine::Module::GameObject::IGameObject& targetObject)
    {
        const auto networkGameObject = targetObject.Components().Catch<NanamiEngine::Module::Network::NetworkGameObject>().lock();
        if (!networkGameObject)
            return true;

        const auto targetId = networkGameObject->GetNetworkObjectId();
        if (targetId == NanamiEngine::Core::Network::NetworkObjectId::Invalid())
            return true;

        const auto* runner = NanamiEngine::Module::Network::NetworkRunnerBase::TryGetInstance();
        if (!runner)
            return true;

        return runner->IsLocallyOwned(targetId);
    }

    template <typename AttackTargetT>
    bool AttackArea<AttackTargetT>::TryPhysicsAttack(
        NanamiEngine::Module::GameObject::IGameObject& fromObject,
        const GameCore::Damage::PhysicsPower damagePower)
    {
        ApplyPhysicsAttack(fromObject, damagePower);
        return !Targets().empty();
    }

    template <typename AttackTargetT>
    const std::vector<typename AttackArea<AttackTargetT>::AttackTarget>&
    AttackArea<AttackTargetT>::Targets() const
    {
        auto& targets = const_cast<std::vector<AttackTarget>&>(attackTargets_);

        targets.erase(
            std::remove_if(
                targets.begin(),
                targets.end(),
                [](const AttackTarget& t) {
                    return t.IsExpired();
                }),
            targets.end()
        );

        return attackTargets_;
    }


    template <typename AttackTargetT>
    void AttackArea<AttackTargetT>::OnTriggerEnter(
        const NanamiEngine::Module::Physics::Manifold& maniFold,
        const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
    {
        const auto owner  = NanamiEngine::Module::Physics::FindBodyOwner(gameObject);
        const auto target = owner->Components().Catch<AttackTargetT>();
        if (target.expired())
            return;

        const auto existing = std::ranges::find_if(attackTargets_, [&](const AttackTarget& entry) { return entry.IsGameObject(owner); });
        if (existing != attackTargets_.end())
        {
            existing->AddPart(gameObject);
            return;
        }

        attackTargets_.emplace_back(owner, target, gameObject);
    }

    template <typename AttackTargetT>
    void AttackArea<AttackTargetT>::OnTriggerExit(
        const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
    {
        for (auto& entry : attackTargets_)
            entry.RemovePart(gameObject);

        std::erase_if(
            attackTargets_,
            [](const AttackTarget& entry)
            {
                return !entry.HasPart();
            }
        );
    }

    template <typename AttackTargetT>
    void AttackArea<AttackTargetT>::OnDrawGui()
    {
        ImGui::TextUnformatted("Attack Area");

        ImGui::Text(
            "Targets: %d",
            static_cast<int>(attackTargets_.size())
        );
        ImGui::Text("NetworkObjectId: %s", GetNetworkObjectId().ToString().c_str());

        ImGui::Separator();
    }
}

// NOTE: ATTACK_AREA_CLASS_VERSION はヘッダ、REGISTER_ATTACK_AREA_TYPE は .cpp に書く
#define ATTACK_AREA_CLASS_VERSION(TYPE)                                                     \
CEREAL_CLASS_VERSION(GamePlay::AttackArea<TYPE>, 2);

#define REGISTER_ATTACK_AREA_TYPE(TYPE)                                                     \
NANAMI_REGISTER_TYPE(GamePlay::AttackArea<TYPE>, NanamiEngine::Module::Component::ComponentBase);
