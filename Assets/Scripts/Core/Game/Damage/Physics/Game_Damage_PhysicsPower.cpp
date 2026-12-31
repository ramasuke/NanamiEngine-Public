#include "Game_Damage_PhysicsPower.h"

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::Damage
{
    PhysicsPower::PhysicsPower(const Damage::DamageAmount amount, const Damage::FlinchPower flinchPower)
        : value_{ amount, flinchPower }
    {
    }

    void PhysicsPower::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("value", value_.value_);
        value_.flinchPower_.OnDrawInputField("flinchPower");
    }
}
