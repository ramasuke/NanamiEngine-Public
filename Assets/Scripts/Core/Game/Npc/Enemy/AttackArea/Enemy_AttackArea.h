#pragma once
#include "Scripts/GamePlay/AttackArea/AttackArea.h"
#include "Scripts/Core/Game/Npc/Enemy/ITakableEnemyAttack/ITakableEnemyAttack.h"
#include <cereal/cereal.hpp>

namespace GameCore::Npc::Enemy
{
    class AttackArea final : public GamePlay::AttackArea<ITakableEnemyAttack>
    {
        void DoAttack(AttackTarget attackTarget, std::unique_ptr<IDamage> context) override;
    };
}

ATTACK_AREA_CLASS_VERSION(GameCore::Npc::Enemy::ITakableEnemyAttack)
#pragma region SerializationMacro
// NOTE: 2 = 基底が NetworkComponent になった版。派生の load が見る
CEREAL_CLASS_VERSION(GameCore::Npc::Enemy::AttackArea, 2);
#pragma endregion
