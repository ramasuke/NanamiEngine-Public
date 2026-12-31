#include "Money.h"

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

namespace GameCore::StatusParameter
{
    void Money::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
    }
}
