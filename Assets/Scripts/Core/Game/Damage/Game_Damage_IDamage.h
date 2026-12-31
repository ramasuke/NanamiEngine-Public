#pragma once
#include <memory>
#include <glm/vec3.hpp>
#include "Scripts/Core/Game/Damage/Flinch/Game_Damage_FlinchPower.h"
#include "Scripts/Core/Game/Damage/Amount/Game_Damage_DamageAmount.h"

namespace GameCore::StatusParameter
{
    struct Health;
}

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace GameCore
{
    struct IDamage
    {
    public:
        virtual ~IDamage() = default;
        virtual Damage::DamageAmount DamageValue() = 0;
        
        [[nodiscard]] virtual glm::vec3 DamageDirection() const = 0;
        [[nodiscard]] virtual Damage::FlinchPower FlinchPower() const { return Damage::FlinchPower(); }
    };
}
