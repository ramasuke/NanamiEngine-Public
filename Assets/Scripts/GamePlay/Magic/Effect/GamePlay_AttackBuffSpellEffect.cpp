#include "GamePlay_AttackBuffSpellEffect.h"

#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/Core/Game/Magic/IMagicCaster.h"
#include "Scripts/Core/Game/PlayerAvatar/Item/Effect/IItemEffectTarget.h"
#include "Scripts/GamePlay/Spawn/GamePlay_PrefabSpawner.h"
#include "Scripts/GamePlay/Magic/GamePlay_MagicSupport.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Magic
{
    GameCore::Magic::MagicCastTarget AttackBuffSpellEffect::Aim(const GameCore::Magic::IMagicCaster& caster) const
    {
        const auto casterObject = caster.CasterObject();

        GameCore::Magic::MagicCastTarget target;
        target.origin    = caster.CastOrigin();
        target.targetPos = casterObject ? casterObject->Transform().GetWorldPos() : caster.CastOrigin();
        target.rotation  = caster.CastRotation();
        target.powerRate = 1.0f;
        return target;
    }

    void AttackBuffSpellEffect::Execute(const GameCore::Magic::IMagicCaster& caster, const GameCore::Magic::MagicCastTarget& target) const
    {
        if (effectPrefab_)
            Spawn::SpawnPrefab(*effectPrefab_.get(), target.targetPos, effectLifeTime_secs_);

        ForEachSupportTarget(target.targetPos, radius_, [this](GameCore::PlayerAvatar::Item::IItemEffectTarget& effectTarget)
        {
            effectTarget.ApplyAttackBuff(rate_, duration_secs_);
        });
    }

    void AttackBuffSpellEffect::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("rate_", rate_);
        LibCore::ImGuiHelper::OnDrawInputField("duration_secs_", duration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("radius_", radius_);
        LibCore::ImGuiHelper::OnDrawInputField("effectPrefab_", effectPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("effectLifeTime_secs_", effectLifeTime_secs_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GamePlay::Magic::AttackBuffSpellEffect, GameCore::Magic::IMagicSpellEffect);
#pragma endregion
