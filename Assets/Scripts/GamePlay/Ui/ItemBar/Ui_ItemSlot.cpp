#include "Ui_ItemSlot.h"

#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void ItemSlot::CatchParts()
    {
        if (isPartsCaught_)
            return;
        isPartsCaught_ = true;

        if (content_)
            contentBaseScale_ = content_->Transform().GetLocalScale();
    }

    void ItemSlot::SetContent(const std::weak_ptr<NanamiEngine::Module::Asset::SpriteFile>& icon, const std::string& countText)
    {
        CatchParts();

        if (icon_)      icon_     ->SetSprite(icon);
        if (countText_) countText_->SetText(countText);
    }

    void ItemSlot::SetSelected(const bool isSelected)
    {
        CatchParts();

        if (countText_)
            countText_->SetTextColor(isSelected ? countSelectedColor_ : countColor_);
    }

    void ItemSlot::Apply(const Appearance& appearance)
    {
        CatchParts();

        if (content_)
            content_->Transform().SetLocalScale(contentBaseScale_ * appearance.scale);

        if (backing_)       backing_      ->SetBlendRate(appearance.bodyAlpha);
        if (icon_)          icon_         ->SetBlendRate(appearance.iconAlpha);
        if (frame_)         frame_        ->SetBlendRate(appearance.frameAlpha);
        if (selectedFrame_) selectedFrame_->SetBlendRate(appearance.selectedFrameAlpha);
        if (selectGlow_)    selectGlow_   ->SetBlendRate(appearance.selectGlowAlpha);
        if (countPill_)     countPill_    ->SetBlendRate(appearance.countAlpha);
        if (countText_)     countText_    ->SetBlendRate(appearance.countAlpha);
    }

    void ItemSlot::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("content_", content_);
        LibCore::ImGuiHelper::OnDrawInputField("backing_", backing_);
        LibCore::ImGuiHelper::OnDrawInputField("icon_", icon_);
        LibCore::ImGuiHelper::OnDrawInputField("frame_", frame_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedFrame_", selectedFrame_);
        LibCore::ImGuiHelper::OnDrawInputField("selectGlow_", selectGlow_);
        LibCore::ImGuiHelper::OnDrawInputField("countPill_", countPill_);
        LibCore::ImGuiHelper::OnDrawInputField("countText_", countText_);
        countColor_.OnDrawGui();
        countSelectedColor_.OnDrawGui();
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::ItemSlot);
#pragma endregion
