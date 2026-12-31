#include "../../Custom_RpcType.h"
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include "Scripts/Core/Game/Npc/Enemy/EnemyBase.h"

namespace
{
    // NOTE: OnDeath は非権威側で呼ばれないため、権威側で死亡確定した敵を他ピアでもローカル破棄する
    struct EnemyDeathRpcRegistration
    {
        EnemyDeathRpcRegistration()
        {
            GameCore::Network::EnemyDeathRpc::OnTargeted<GameCore::Npc::EnemyBase>(
                [](GameCore::Npc::EnemyBase& enemy)
                {
                    enemy.NotifyDefeated();
                    if (const auto entity = enemy.Entity().lock())
                        entity->OnDestroy();
                },
                NanamiEngine::Module::Network::RpcOwnershipFilter::SkipIfOwner);
        }
    };
    static EnemyDeathRpcRegistration s_enemyDeathRpcRegistration;
}
