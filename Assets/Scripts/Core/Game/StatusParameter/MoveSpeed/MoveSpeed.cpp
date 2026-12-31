#include "MoveSpeed.h"
#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

void GameCore::StatusParameter::MoveSpeed::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
}
