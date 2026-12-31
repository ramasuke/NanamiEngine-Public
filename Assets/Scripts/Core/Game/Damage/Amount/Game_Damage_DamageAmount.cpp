#include "Game_Damage_DamageAmount.h"

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::Damage
{
    void DamageAmount::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("value", value_);
    }
}
