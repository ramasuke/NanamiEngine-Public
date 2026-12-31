#include "Ui_EventBoard_EventPage.h"

#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void EventBoardEventPage::BuildRows(const size_t count)
    {
        rows_.Build(rowPrefab_, rowsRoot_, count, rowSpacing_px_);
    }

    void EventBoardEventPage::SubscribeOnClickRow(std::function<void(size_t)> onClick) const
    {
        rows_.SubscribeOnClick(std::move(onClick));
    }

    void EventBoardEventPage::Bind(const EventBoardModel& model) const
    {
        rows_.Bind(model.Entries(), model.Cursor(), moreAboveMark_, moreBelowMark_);
        ShowDetail(model.Selected());
    }

    void EventBoardEventPage::ShowDetail(const EventBoardEntry* entry) const
    {
        if (const auto root = detailRoot_.get())
            root->SetEnable(entry != nullptr);
        if (const auto empty = emptyText_.get())
            empty->SetEnable(entry == nullptr);
        if (!entry)
            return;

        const auto& notice = *entry->notice;
        if (const auto banner = detailBanner_.get())
        {
            const auto sprite = notice.BannerSprite();
            banner->SetEnable(sprite != nullptr);
            if (sprite)
                banner->SetSprite(sprite);
        }
        detailTitleText_ ->SetText(notice.Title());
        detailTagText_   ->SetText(notice.TagText());
        detailPeriodText_->SetText(entry->periodText);
        detailStatusText_->SetText(entry->statusText);
        detailStatusText_->SetTextColor(entry->isOngoing ? ongoingStatusColor_ : upcomingStatusColor_);
        
        if (const auto stamp = detailOngoingStamp_.get())
            stamp->SetEnable(entry->isOngoing);

        const auto& lines = notice.DescriptionLines();
        for (size_t i = 0; i < detailDescriptionLines_.size(); ++i)
        {
            const auto text = detailDescriptionLines_[i].get();
            if (!text)
                continue;

            const bool hasLine = i < lines.size();
            text->SetEnable(hasLine);
            if (hasLine)
                text->SetText(lines[i]);
        }
    }

    void EventBoardEventPage::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("rowPrefab_", rowPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("rowsRoot_", rowsRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("rowSpacing_px_", rowSpacing_px_);
        LibCore::ImGuiHelper::OnDrawInputField("maxVisibleRows_", maxVisibleRows_);
        LibCore::ImGuiHelper::OnDrawInputField("moreAboveMark_", moreAboveMark_);
        LibCore::ImGuiHelper::OnDrawInputField("moreBelowMark_", moreBelowMark_);
        LibCore::ImGuiHelper::OnDrawInputField("detailRoot_", detailRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("detailBanner_", detailBanner_);
        LibCore::ImGuiHelper::OnDrawInputField("detailTitleText_", detailTitleText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailTagText_", detailTagText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailPeriodText_", detailPeriodText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailStatusText_", detailStatusText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailOngoingStamp_", detailOngoingStamp_);
        LibCore::ImGuiHelper::OnDrawInputField("detailDescriptionLines_", detailDescriptionLines_, [this]
        {
            if (ImGui::Button("Add Line"))
            {
                detailDescriptionLines_.emplace_back();
            }
        });
        LibCore::ImGuiHelper::OnDrawInputField("emptyText_", emptyText_);
        LibCore::ImGuiHelper::OnDrawInputField("ongoingStatusColor_", ongoingStatusColor_);
        LibCore::ImGuiHelper::OnDrawInputField("upcomingStatusColor_", upcomingStatusColor_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::EventBoardEventPage);
#pragma endregion
