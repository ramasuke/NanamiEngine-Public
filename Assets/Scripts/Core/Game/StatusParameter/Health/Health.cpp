#include "Health.h"

#include <cassert>

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::StatusParameter
{
    void Health::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
    }

    float Health::operator/(const Health& rhs) const
    {
        assert(rhs.value_ != 0 && "Health division by zero");
        return static_cast<float>(this->value_) / static_cast<float>(rhs.value_);
    }
}
