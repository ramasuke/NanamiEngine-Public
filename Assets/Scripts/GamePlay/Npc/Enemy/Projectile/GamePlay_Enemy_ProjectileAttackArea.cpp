#include "GamePlay_Enemy_ProjectileAttackArea.h"

#include <algorithm>

#include <Engine/Module/Physics/Engine_Physics_Physics.h>
#include "Scripts/Core/Game/Damage/Physics/Game_Damage_Physics.h"
#include "Scripts/Core/Game/Npc/Enemy/AttackArea/Enemy_AttackArea.h"
#include "Scripts/Core/Game/Npc/Enemy/ITakableEnemyAttack/ITakableEnemyAttack.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Npc::Enemy
{
    void AttackProjectile::SetDamage(const GameCore::Damage::PhysicsPower power)
    {
        power_ = power;
    }

    void AttackProjectile::OnTriggerEnter(
        const NanamiEngine::Module::Physics::Manifold&,
        const std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject>& gameObject)
    {
        // NOTE: ダメージ0の投射物は演出専用なので被弾リアクションも起こさない
        if (power_.Value() <= GameCore::Damage::DamageAmount(0))
            return;

        const auto owner  = NanamiEngine::Module::Physics::FindBodyOwner(gameObject);
        const auto target = owner->Components().Catch<GameCore::Npc::Enemy::ITakableEnemyAttack>().lock();
        if (!target)
            return;

        const bool isAlreadyHit = std::ranges::any_of(hitObjects_,
            [&](const std::weak_ptr<NanamiEngine::Module::GameObject::IGameObject>& hit) { return hit.lock() == owner; });
        if (isAlreadyHit)
            return;

        if (!GameCore::Npc::Enemy::AttackArea::IsDamageApplicableTarget(*owner))
            return;

        const auto self = Entity().lock();
        if (!self)
            return;

        hitObjects_.emplace_back(owner);
        target->OnTakeDamage(std::make_unique<GameCore::Damage::Physics>(
            *self, *owner, power_));
    }

    void AttackProjectile::OnDrawGui()
    {
        ImGui::Text("Damage: %d", power_.Value().AsPrimitive());
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Npc::Enemy::AttackProjectile);
#pragma endregion
