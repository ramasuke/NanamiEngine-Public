#include "Enemy_Behaviour_Action_AttachParticle.h"

#include "Scripts/GamePlay/Spawn/GamePlay_PrefabSpawner.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::AttachParticle::DoTick(const TickContext& context)
    {
        // NOTE: プレハブ未設定は「演出無し」として扱う
        if (!particlePrefab_)
            return TickStatus::Success;

        // NOTE: 付いて行く動きは同期しない。シングルプレイの序章の演出用
        GamePlay::Spawn::SpawnAttachedPrefab(*particlePrefab_.get(), position_, target_.get(), lifeTime_);
        return TickStatus::Success;
    }

    void Action::AttachParticle::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("position_", position_);
        LibCore::ImGuiHelper::OnDrawInputField("lifeTime_", lifeTime_);
        LibCore::ImGuiHelper::OnDrawInputField("target_", target_);
        LibCore::ImGuiHelper::OnDrawInputField("particlePrefab_", particlePrefab_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::AttachParticle, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
