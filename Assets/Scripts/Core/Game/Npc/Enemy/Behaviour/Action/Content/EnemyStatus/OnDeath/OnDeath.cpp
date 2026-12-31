#include "OnDeath.h"

#include "Scripts/Core/Game/Game.h"
#include <Engine/Module/Component/Animator/Animator.h>
#include "Scripts/Core/Game/Scene/Main/Group/Main_GameSceneGroup.h"
#include "Scripts/Core/Game/Scene/Main/Content/Title/TitleScene.h"
#include "Scripts/Core/Network/Rpc/Custom_RpcType.h"
#include "Scripts/Core/Game/Npc/Enemy/Status/EnemyStatus.h"
#include "Scripts/Core/Game/Npc/Enemy/EnemyBase.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::OnDeath::DoTick(const TickContext& context)
    {
        if (context.EnemyStatus()->Get().Health() > StatusParameter::Health(0))
            return TickStatus::Failure;

        // NOTE: 権威側限定Tickなら、他ピアにも同じ NetworkObjectId の個体を破棄させる
        if (context.IsNetworkAuthority())
            GameCore::Network::EnemyDeathRpc::Send(context.NetworkObjectId(), NanamiEngine::Core::Network::DeliveryMode::Reliable);

        // NOTE: 協力プレイでは各ピアがそれぞれのプレイヤーの記録帳に付ける
        if (const auto enemy = context.EnemyGameObject().Components().Catch<EnemyBase>().lock())
            enemy->NotifyDefeated();

        context.EnemyGameObject().OnDestroy();
        return TickStatus::Success;
    }

    void Action::OnDeath::DoDrawGui()
    {   
        LibCore::ImGuiHelper::OnDrawInputField("animatorSetParam_", animatorSetParam_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::OnDeath, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
