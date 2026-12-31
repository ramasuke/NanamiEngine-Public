#pragma once
#include "Game_Damage_PhysicsPower.h"
#include <glm/vec3.hpp>
#include "Scripts/Core/Game/Damage/Game_Damage_IDamage.h"

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace GameCore::Damage
{
    struct Physics final : IDamage
    {
        Physics(NanamiEngine::Module::GameObject::IGameObject& from,
                NanamiEngine::Module::GameObject::IGameObject& to,
                PhysicsPower damageValue);
        Damage::DamageAmount DamageValue() override;
        [[nodiscard]] glm::vec3 DamageDirection() const override;
        [[nodiscard]] Damage::FlinchPower FlinchPower() const override { return damageValue_.FlinchPower(); }

    private:
        glm::vec3 damageDirection_;
        PhysicsPower damageValue_;
    };
}
