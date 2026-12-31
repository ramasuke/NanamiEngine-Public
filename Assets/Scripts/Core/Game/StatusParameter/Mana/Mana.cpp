#include "Mana.h"

#include <cassert>

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::StatusParameter
{
    void Mana::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
    }

    float Mana::operator/(const Mana& rhs) const
    {
        assert(rhs.value_ != 0.0f && "Mana division by zero");
        return value_ / rhs.value_;
    }
}
