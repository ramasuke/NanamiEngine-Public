#include "Ui_ShopRow.h"

#include <string>

#include "Scripts/GamePlay/Ui/Format/Ui_MoneyFormat.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void ShopRow::Bind(const ShopRowContent& content)
    {
        const auto& item = content.item;
        if (const auto icon = iconRenderer_.get())
            icon->SetSprite(std::weak_ptr<NanamiEngine::Module::Asset::SpriteFile>(item ? item->IconSprite() : nullptr));
        if (const auto name = nameText_.get())
            name->SetText(item ? item->DisplayName() : std::string());
        if (const auto owned = ownedText_.get())
            owned->SetText(item ? "手持ち " + std::to_string(content.owned) + "/" + std::to_string(item->MaxStack()) : std::string());
        if (const auto price = priceText_.get())
        {
            price->SetText(FormatMoney(content.price));
            price->SetTextColor(content.isAffordable ? priceColor_ : unaffordablePriceColor_);
        }
    }

    void ShopRow::SubscribeOnClick(std::function<void()> onClick)
    {
        const auto button = selectButton_.get();
        if (!button)
            return;

        button->OnClick().Subscribe([onClick](NanamiEngine::Module::NanamiUi::MouseState)
        {
            onClick();
        }).AddTo(this);
    }

    void ShopRow::SetHighlighted(const bool isHighlighted) const
    {
        if (const auto mark = selectMark_.get())
            mark->SetEnable(isHighlighted);
    }

    void ShopRow::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("iconRenderer_", iconRenderer_);
        LibCore::ImGuiHelper::OnDrawInputField("nameText_", nameText_);
        LibCore::ImGuiHelper::OnDrawInputField("ownedText_", ownedText_);
        LibCore::ImGuiHelper::OnDrawInputField("priceText_", priceText_);
        LibCore::ImGuiHelper::OnDrawInputField("selectMark_", selectMark_);
        LibCore::ImGuiHelper::OnDrawInputField("selectButton_", selectButton_);
        LibCore::ImGuiHelper::OnDrawInputField("priceColor_", priceColor_);
        LibCore::ImGuiHelper::OnDrawInputField("unaffordablePriceColor_", unaffordablePriceColor_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::ShopRow);
#pragma endregion
