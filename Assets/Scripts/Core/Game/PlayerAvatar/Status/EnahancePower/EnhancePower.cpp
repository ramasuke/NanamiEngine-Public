#include "EnhancePower.h"

#include <Engine/LibCore/ImGui/Helper/ImGuiHelper.h>

void GameCore::PlayerAvatar::EnhancePower::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("value_", value_);
}