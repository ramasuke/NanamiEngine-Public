#include "Stamina.h"

#include <cassert>

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::StatusParameter
{
    void Stamina::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
    }

    float Stamina::operator/(const Stamina& rhs) const
    {
        assert(rhs.value_ != 0.0f && "Stamina division by zero");
        return value_ / rhs.value_;
    }
}
