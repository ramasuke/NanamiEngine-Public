#include "GamePlay_ProjectileSpellEffect.h"

#include <algorithm>

#include <glm/geometric.hpp>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/Core/Game/Magic/IMagicCaster.h"
#include "Scripts/GamePlay/Magic/Component/GamePlay_MagicProjectile.h"
#include "Scripts/GamePlay/Magic/GamePlay_MagicAim.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Magic
{
    GameCore::Magic::MagicCastTarget ProjectileSpellEffect::Aim(const GameCore::Magic::IMagicCaster& caster) const
    {
        GameCore::Magic::MagicCastTarget target;
        target.origin    = caster.CastOrigin();
        target.targetPos = AimPoint(caster, range_);
        target.rotation  = LookRotation(target.origin, target.targetPos, caster.CastRotation());
        target.powerRate = caster.SpellPowerRate();
        return target;
    }

    void ProjectileSpellEffect::Execute(const GameCore::Magic::IMagicCaster& caster, const GameCore::Magic::MagicCastTarget& target) const
    {
        if (!projectilePrefab_ || speed_ <= 0.0f)
            return;

        const auto projectile = NanamiEngine::Scene::GameObject::Instantiate(*projectilePrefab_.get(), target.origin, target.rotation).lock();
        if (!projectile)
            return;

        const auto magicProjectile = projectile->Components().Catch<MagicProjectile>().lock();
        if (!magicProjectile)
            return;

        const glm::vec3 direction = glm::normalize(glm::vec3(target.rotation * glm::vec3(0.0f, 0.0f, -1.0f)));
        const float flightDistance = (std::max)(glm::distance(target.origin, target.targetPos), range_);
        magicProjectile->Launch(caster.CasterObject(),
                                ScaledPower(power_, target.powerRate),
                                direction * speed_,
                                flightDistance / speed_ * lifetimeMargin_);
    }

    void ProjectileSpellEffect::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("projectilePrefab_", projectilePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("power_", power_);
        LibCore::ImGuiHelper::OnDrawInputField("speed_", speed_);
        LibCore::ImGuiHelper::OnDrawInputField("range_", range_);
        LibCore::ImGuiHelper::OnDrawInputField("lifetimeMargin_", lifetimeMargin_);
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GamePlay::Magic::ProjectileSpellEffect, GameCore::Magic::IMagicSpellEffect);
#pragma endregion
