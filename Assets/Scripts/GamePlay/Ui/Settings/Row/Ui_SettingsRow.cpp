#include "Ui_SettingsRow.h"

#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void SettingsRowUi::Show(const std::string& label, const std::string& value)
    {
        if (const auto text = labelText_.get())
            text->SetText(label);
        if (const auto text = valueText_.get())
            text->SetText(value);
    }

    void SettingsRowUi::SetSelected(const bool isSelected)
    {
        const NanamiEngine::Color32 color = isSelected ? selectedColor_ : unselectedColor_;
        if (const auto text = labelText_.get())
            text->SetTextColor(color);
        if (const auto text = valueText_.get())
            text->SetTextColor(color);
        if (const auto band = band_.get())
            band->SetEnable(isSelected);
        if (const auto arrow = leftArrow_.get())
            arrow->SetEnable(isSelected);
        if (const auto arrow = rightArrow_.get())
            arrow->SetEnable(isSelected);
    }

    void SettingsRowUi::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("labelText_", labelText_);
        LibCore::ImGuiHelper::OnDrawInputField("valueText_", valueText_);
        LibCore::ImGuiHelper::OnDrawInputField("band_", band_);
        LibCore::ImGuiHelper::OnDrawInputField("leftArrow_", leftArrow_);
        LibCore::ImGuiHelper::OnDrawInputField("rightArrow_", rightArrow_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedColor_", selectedColor_);
        LibCore::ImGuiHelper::OnDrawInputField("unselectedColor_", unselectedColor_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::SettingsRowUi);
#pragma endregion
