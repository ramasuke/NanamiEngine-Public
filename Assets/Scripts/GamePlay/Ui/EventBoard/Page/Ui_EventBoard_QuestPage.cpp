#include "Ui_EventBoard_QuestPage.h"

#include <algorithm>

#include <Engine/Core/Platform/Draw2D/Draw2D.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void EventBoardQuestPage::BuildRows(const size_t count)
    {
        rows_.Build(rowPrefab_, rowsRoot_, count, rowSpacing_px_);
    }

    void EventBoardQuestPage::SubscribeOnClickRow(std::function<void(size_t)> onClick) const
    {
        rows_.SubscribeOnClick(std::move(onClick));
    }

    void EventBoardQuestPage::Bind(const QuestBoardModel& model) const
    {
        rows_.Bind(model.Entries(), model.Cursor(), moreAboveMark_, moreBelowMark_);
        ShowDetail(model.Selected());
    }

    void EventBoardQuestPage::FitPhotoToFrame(const NanamiEngine::Platform::GraphHandle photoHandle) const
    {
        const auto size = NanamiEngine::Platform::Draw2D::GraphSize(photoHandle);
        if (!size || size->x <= 0 || size->y <= 0)
            return;
        const int width = size->x, height = size->y;

        // NOTE: 枠からはみ出す分は 10px の枠の縁が隠すので、隙間が出ないよう大きい方の倍率で覆う
        const float scale = std::max(detailPhotoSize_px_.x / static_cast<float>(width),
                                     detailPhotoSize_px_.y / static_cast<float>(height));
        detailPhoto_->Transform().SetLocalScale(glm::vec3(scale, scale, 1.0f));
    }

    void EventBoardQuestPage::ShowDetail(const QuestBoardEntry* entry) const
    {
        if (const auto root = detailRoot_.get())
            root->SetEnable(entry != nullptr);
        if (const auto empty = emptyText_.get())
            empty->SetEnable(entry == nullptr);
        if (!entry)
            return;

        const auto& quest = *entry->quest;
        const auto stage  = quest.Stage();
        const auto photo  = stage ? stage->ThumbnailSprite() : nullptr;
        if (const auto photoRoot = detailPhotoRoot_.get())
            photoRoot->SetEnable(photo != nullptr);
        if (photo)
        {
            detailPhoto_->SetSprite(photo);
            FitPhotoToFrame(photo->GetDxLibHandle());
        }

        const auto event = quest.Event();
        detailEventChip_->SetEnable(event != nullptr);
        detailEventText_->SetEnable(event != nullptr);
        if (event)
            detailEventText_->SetText(event->Title());

        detailTitleText_ ->SetText(entry->titleText);
        detailClientText_->SetText(quest.ClientName());
        detailPlaceText_ ->SetText(entry->placeText);
        detailStateText_ ->SetText(entry->stateText);
        detailStateText_ ->SetTextColor(entry->state == QuestBoardState::Taking ? takingStateColor_ : defaultStateColor_);
        detailGoalText_  ->SetText(entry->goalText);
        detailRewardText_->SetText(entry->rewardText);
        detailLimitText_ ->SetText(entry->limitText);

        const auto& lines = quest.DescriptionLines();
        for (size_t i = 0; i < detailDescriptionLines_.size(); ++i)
        {
            const auto text = detailDescriptionLines_[i].get();
            if (!text)
                continue;

            const bool hasLine = entry->state != QuestBoardState::Locked && i < lines.size();
            text->SetEnable(hasLine);
            if (hasLine)
                text->SetText(lines[i]);
        }

        const QuestBoardStampSprites stamps{ takingSealSprite_.get(), clearedSealSprite_.get(), preparingSealSprite_.get(), lockedSealSprite_.get() };
        const auto seal = stamps.For(entry->state);
        detailSeal_->SetSprite(seal ? seal : openSealSprite_.get());
    }

    void EventBoardQuestPage::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("rowPrefab_", rowPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("rowsRoot_", rowsRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("rowSpacing_px_", rowSpacing_px_);
        LibCore::ImGuiHelper::OnDrawInputField("maxVisibleRows_", maxVisibleRows_);
        LibCore::ImGuiHelper::OnDrawInputField("moreAboveMark_", moreAboveMark_);
        LibCore::ImGuiHelper::OnDrawInputField("moreBelowMark_", moreBelowMark_);
        LibCore::ImGuiHelper::OnDrawInputField("detailRoot_", detailRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("detailPhotoRoot_", detailPhotoRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("detailPhoto_", detailPhoto_);
        LibCore::ImGuiHelper::OnDrawInputField("detailEventChip_", detailEventChip_);
        LibCore::ImGuiHelper::OnDrawInputField("detailEventText_", detailEventText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailTitleText_", detailTitleText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailClientText_", detailClientText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailPlaceText_", detailPlaceText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailStateText_", detailStateText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailGoalText_", detailGoalText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailRewardText_", detailRewardText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailLimitText_", detailLimitText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailDescriptionLines_", detailDescriptionLines_, [this]
        {
            if (ImGui::Button("Add Line"))
            {
                detailDescriptionLines_.emplace_back();
            }
        });
        LibCore::ImGuiHelper::OnDrawInputField("detailSeal_", detailSeal_);
        LibCore::ImGuiHelper::OnDrawInputField("emptyText_", emptyText_);
        LibCore::ImGuiHelper::OnDrawInputField("openSealSprite_", openSealSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("takingSealSprite_", takingSealSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("clearedSealSprite_", clearedSealSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("preparingSealSprite_", preparingSealSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("lockedSealSprite_", lockedSealSprite_);
        ImGui::InputFloat2("detailPhotoSize_px_", &detailPhotoSize_px_.x);
        LibCore::ImGuiHelper::OnDrawInputField("takingStateColor_", takingStateColor_);
        LibCore::ImGuiHelper::OnDrawInputField("defaultStateColor_", defaultStateColor_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::EventBoardQuestPage);
#pragma endregion
