#include "Enemy_Behaviour_Action_IsTargetInAttackArea.h"

#include <algorithm>

#include "Scripts/Core/Game/PlayerAvatar/IPlayerAvatar.h"
#include "Scripts/Core/Game/Npc/Enemy/AttackArea/Enemy_AttackArea.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::IsTargetInAttackArea::DoTick(const TickContext& context)
    {
        const auto& attackArea = context.CatchPrefabObject<AttackArea>(attackAreaName_);
        // NOTE: 壊せる小物も ITakableEnemyAttack として入ってくるので、プレイヤーだけを見る
        const bool hasTarget = std::ranges::any_of(attackArea.Targets(), [](const AttackArea::AttackTarget& target)
        {
            return !target.GameObject().Components().Catch<IPlayerAvatar>().expired();
        });
        return (isInner_ == hasTarget) ? TickStatus::Success : TickStatus::Failure;
    }

    void Action::IsTargetInAttackArea::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("attackAreaName_", attackAreaName_);
        LibCore::ImGuiHelper::OnDrawInputField("isInner_", isInner_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::IsTargetInAttackArea, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
