#include "Ui_EventBoard_RestorationRow.h"

#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void EventBoardRestorationRow::EnsureComponents()
    {
        if (selectButton_ && ticketRenderer_)
            return;

        selectButton_   = RequireComponent<NanamiEngine::Module::NanamiUi::Button>();
        ticketRenderer_ = RequireComponent<NanamiEngine::Module::Component::ImageRenderer>();
        baseScale_      = Transform().GetLocalScale();
    }

    void EventBoardRestorationRow::OnAwake()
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

    void EventBoardRestorationRow::Bind(const RestorationBoardEntry& entry)
    {
        EnsureComponents();

        nameText_->SetText(entry.facility->Name());
        costText_->SetText(entry.costText);
        noteText_->SetText(entry.noteText);
        const bool isRefused = entry.state == RestorationBoardState::Open && !entry.isAffordable;
        noteText_->SetTextColor(isRefused ? refusedNoteColor_ : defaultNoteColor_);

        const auto stamp = entry.state == RestorationBoardState::Restored ? restoredStampSprite_.get()
                         : entry.state == RestorationBoardState::Locked   ? lockedStampSprite_.get()
                         : nullptr;
        stateStamp_->SetEnable(stamp != nullptr);
        if (stamp)
            stateStamp_->SetSprite(stamp);
    }

    void EventBoardRestorationRow::SubscribeOnClickSelectButton(std::function<void()> onClick)
    {
        EnsureComponents();
        selectButton_->OnClick().Subscribe([onClick](NanamiEngine::Module::NanamiUi::MouseState)
        {
            onClick();
        }).AddTo(this);
    }

    void EventBoardRestorationRow::SetHighlighted(const bool isHighlighted)
    {
        isHighlighted_ = isHighlighted;
        RefreshAppearance();
    }

    void EventBoardRestorationRow::RefreshAppearance() const
    {
        ticketRenderer_->SetSprite(isHighlighted_ || isHovering_ ? selectedTicketSprite_.get() : unselectedTicketSprite_.get());
        waxSeal_->SetEnable(isHighlighted_);
        Transform().SetLocalScale(isHighlighted_ ? baseScale_ * selectedScale_ : baseScale_);
    }

    void EventBoardRestorationRow::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("nameText_", nameText_);
        LibCore::ImGuiHelper::OnDrawInputField("costText_", costText_);
        LibCore::ImGuiHelper::OnDrawInputField("noteText_", noteText_);
        LibCore::ImGuiHelper::OnDrawInputField("stateStamp_", stateStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("waxSeal_", waxSeal_);
        LibCore::ImGuiHelper::OnDrawInputField("restoredStampSprite_", restoredStampSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("lockedStampSprite_", lockedStampSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedTicketSprite_", selectedTicketSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("unselectedTicketSprite_", unselectedTicketSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("hoverSound_", hoverSound_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedScale_", selectedScale_);
        LibCore::ImGuiHelper::OnDrawInputField("defaultNoteColor_", defaultNoteColor_);
        LibCore::ImGuiHelper::OnDrawInputField("refusedNoteColor_", refusedNoteColor_);
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::EventBoardRestorationRow);
#pragma endregion
