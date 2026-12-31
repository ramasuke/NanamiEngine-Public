#include "Ui_EventBoard_Row.h"

#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void EventBoardRow::EnsureComponents()
    {
        if (selectButton_ && noticeRenderer_)
            return;

        selectButton_   = RequireComponent<NanamiEngine::Module::NanamiUi::Button>();
        noticeRenderer_ = RequireComponent<NanamiEngine::Module::Component::ImageRenderer>();
        baseScale_      = Transform().GetLocalScale();
    }

    void EventBoardRow::OnAwake()
    {
        EnsureComponents();

        selectButton_->OnHover().Subscribe([this](auto)
        {
            Sound::UiSoundBank::Play(uiSounds_, hoverSound_, Sound::UiSe::Cursor);
            isHovering_ = true;
            RefreshAppearance();
        }).AddTo(this);
        selectButton_->OnHoverExit().Subscribe([this](auto)
        {
            isHovering_ = false;
            RefreshAppearance();
        }).AddTo(this);
    }

    void EventBoardRow::Bind(const EventBoardEntry& entry)
    {
        EnsureComponents();

        titleText_ ->SetText(entry.notice->Title());
        statusText_->SetText(entry.statusText);
        statusText_->SetTextColor(entry.isOngoing ? ongoingStatusColor_ : upcomingStatusColor_);
        ongoingStamp_->SetEnable(entry.isOngoing);
    }

    void EventBoardRow::SubscribeOnClickSelectButton(std::function<void()> onClick)
    {
        EnsureComponents();
        selectButton_->OnClick().Subscribe([onClick](NanamiEngine::Module::NanamiUi::MouseState)
        {
            onClick();
        }).AddTo(this);
    }

    void EventBoardRow::SetHighlighted(const bool isHighlighted)
    {
        isHighlighted_ = isHighlighted;
        RefreshAppearance();
    }

    void EventBoardRow::RefreshAppearance() const
    {
        noticeRenderer_->SetSprite(isHighlighted_ || isHovering_ ? selectedNoticeSprite_.get() : unselectedNoticeSprite_.get());
        waxSeal_->SetEnable(isHighlighted_);
        Transform().SetLocalScale(isHighlighted_ ? baseScale_ * selectedScale_ : baseScale_);
    }

    void EventBoardRow::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("titleText_", titleText_);
        LibCore::ImGuiHelper::OnDrawInputField("statusText_", statusText_);
        LibCore::ImGuiHelper::OnDrawInputField("ongoingStamp_", ongoingStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("waxSeal_", waxSeal_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedNoticeSprite_", selectedNoticeSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("unselectedNoticeSprite_", unselectedNoticeSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("hoverSound_", hoverSound_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedScale_", selectedScale_);
        LibCore::ImGuiHelper::OnDrawInputField("ongoingStatusColor_", ongoingStatusColor_);
        LibCore::ImGuiHelper::OnDrawInputField("upcomingStatusColor_", upcomingStatusColor_);
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::EventBoardRow);
#pragma endregion
