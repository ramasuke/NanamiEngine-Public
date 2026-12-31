#include "../../Custom_RpcType.h"
#include "Scripts/Core/Game/Npc/Enemy/EnemyBase.h"

namespace
{
    // NOTE: 非権威側の BT にはダメージが入らないため、権威側の敵 HP を他ピアの同じ個体へ反映する
    struct EnemyHealthRpcRegistration
    {
        EnemyHealthRpcRegistration()
        {
            GameCore::Network::EnemyHealthRpc::OnTargeted<GameCore::Npc::EnemyBase>(
                [](GameCore::Npc::EnemyBase& enemy, const int health)
                {
                    enemy.ApplyNetworkHealth(GameCore::StatusParameter::Health(health));
                },
                NanamiEngine::Module::Network::RpcOwnershipFilter::SkipIfOwner);
        }
    };
    static EnemyHealthRpcRegistration s_enemyHealthRpcRegistration;
}
