#pragma once
#include "Scripts/GamePlay/AttackArea/AttackArea.h"
#include "Scripts/Core/Game/PlayerAvatar/ITakablePlayerAttack/ITakablePlayerAttack.h"

namespace GameCore::PlayerAvatar
{
    class PlayerAttackArea final : public GamePlay::AttackArea<ITakablePlayerAttack>
    {
        void DoAttack(AttackTarget attackTarget, std::unique_ptr<IDamage> context) override;
        void OnRemoteOwnedTarget(AttackTarget& attackTarget, NanamiEngine::Module::GameObject::IGameObject& fromObject, Damage::PhysicsPower damagePower) override;
    };
}

ATTACK_AREA_CLASS_VERSION(GameCore::PlayerAvatar::ITakablePlayerAttack)
#pragma region SerializationMacro
// NOTE: 2 = 基底が NetworkComponent になった版。派生の load が見る
CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::PlayerAttackArea, 2);
#pragma endregion
