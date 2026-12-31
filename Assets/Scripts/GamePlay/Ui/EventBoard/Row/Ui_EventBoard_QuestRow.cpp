#include "Ui_EventBoard_QuestRow.h"

#include <Engine/Module/GameObject/Transform/Transform.h>
#include "Scripts/GamePlay/Sound/UiSoundBank.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> QuestBoardStampSprites::For(const QuestBoardState state) const
    {
        switch (state)
        {
        case QuestBoardState::Taking:    return taking;
        case QuestBoardState::Cleared:   return cleared;
        case QuestBoardState::Preparing: return preparing;
        case QuestBoardState::Locked:    return locked;
        case QuestBoardState::Open:      return nullptr;
        }
        return nullptr;
    }

    void EventBoardQuestRow::EnsureComponents()
    {
        if (selectButton_ && ticketRenderer_)
            return;

        selectButton_   = RequireComponent<NanamiEngine::Module::NanamiUi::Button>();
        ticketRenderer_ = RequireComponent<NanamiEngine::Module::Component::ImageRenderer>();
        baseScale_      = Transform().GetLocalScale();
    }

    void EventBoardQuestRow::OnAwake()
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

    void EventBoardQuestRow::Bind(const QuestBoardEntry& entry)
    {
        EnsureComponents();

        titleText_ ->SetText(entry.titleText);
        placeText_ ->SetText(entry.placeText);
        rewardText_->SetText(entry.rewardText);
        eventChip_->SetEnable(entry.isEventQuest);

        const QuestBoardStampSprites stamps{ takingStampSprite_.get(), clearedStampSprite_.get(), preparingStampSprite_.get(), lockedStampSprite_.get() };
        const auto stamp = stamps.For(entry.state);
        stateStamp_->SetEnable(stamp != nullptr);
        if (stamp)
            stateStamp_->SetSprite(stamp);
    }

    void EventBoardQuestRow::SubscribeOnClickSelectButton(std::function<void()> onClick)
    {
        EnsureComponents();
        selectButton_->OnClick().Subscribe([onClick](NanamiEngine::Module::NanamiUi::MouseState)
        {
            onClick();
        }).AddTo(this);
    }

    void EventBoardQuestRow::SetHighlighted(const bool isHighlighted)
    {
        isHighlighted_ = isHighlighted;
        RefreshAppearance();
    }

    void EventBoardQuestRow::RefreshAppearance() const
    {
        ticketRenderer_->SetSprite(isHighlighted_ || isHovering_ ? selectedTicketSprite_.get() : unselectedTicketSprite_.get());
        waxSeal_->SetEnable(isHighlighted_);
        Transform().SetLocalScale(isHighlighted_ ? baseScale_ * selectedScale_ : baseScale_);
    }

    void EventBoardQuestRow::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("titleText_", titleText_);
        LibCore::ImGuiHelper::OnDrawInputField("placeText_", placeText_);
        LibCore::ImGuiHelper::OnDrawInputField("rewardText_", rewardText_);
        LibCore::ImGuiHelper::OnDrawInputField("eventChip_", eventChip_);
        LibCore::ImGuiHelper::OnDrawInputField("stateStamp_", stateStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("waxSeal_", waxSeal_);
        LibCore::ImGuiHelper::OnDrawInputField("takingStampSprite_", takingStampSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("clearedStampSprite_", clearedStampSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("preparingStampSprite_", preparingStampSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("lockedStampSprite_", lockedStampSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedTicketSprite_", selectedTicketSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("unselectedTicketSprite_", unselectedTicketSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("hoverSound_", hoverSound_);
        LibCore::ImGuiHelper::OnDrawInputField("selectedScale_", selectedScale_);
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::EventBoardQuestRow);
#pragma endregion
