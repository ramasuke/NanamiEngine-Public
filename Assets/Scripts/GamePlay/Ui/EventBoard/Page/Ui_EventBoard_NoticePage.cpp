#include "Ui_EventBoard_NoticePage.h"

#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void EventBoardNoticePage::BuildRows(const size_t count)
    {
        rows_.Build(rowPrefab_, rowsRoot_, count, rowSpacing_px_);
    }

    void EventBoardNoticePage::SubscribeOnClickRow(std::function<void(size_t)> onClick) const
    {
        rows_.SubscribeOnClick(std::move(onClick));
    }

    void EventBoardNoticePage::Bind(const NoticeBoardModel& model) const
    {
        rows_.Bind(model.Entries(), model.Cursor(), moreAboveMark_, moreBelowMark_);
        ShowDetail(model.Selected());
    }

    void EventBoardNoticePage::ShowDetail(const NoticeBoardEntry* entry) const
    {
        if (const auto root = detailRoot_.get())
            root->SetEnable(entry != nullptr);
        if (const auto empty = emptyText_.get())
            empty->SetEnable(entry == nullptr);
        if (!entry)
            return;

        const auto& announcement = *entry->announcement;
        const auto hanko = FindAnnouncementKindSprite(kindHankoSprites_, announcement.Kind());
        detailKindHanko_->SetEnable(hanko != nullptr);
        if (hanko)
            detailKindHanko_->SetSprite(hanko);
        detailDateText_ ->SetText(entry->dateTimeText);
        detailTitleText_->SetText(announcement.Title());

        const auto& lines = announcement.BodyLines();
        for (size_t i = 0; i < detailBodyLines_.size(); ++i)
        {
            const auto text = detailBodyLines_[i].get();
            if (!text)
                continue;

            const bool hasLine = i < lines.size();
            text->SetEnable(hasLine);
            if (hasLine)
                text->SetText(lines[i]);
        }
    }

    void EventBoardNoticePage::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("rowPrefab_", rowPrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("rowsRoot_", rowsRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("rowSpacing_px_", rowSpacing_px_);
        LibCore::ImGuiHelper::OnDrawInputField("maxVisibleRows_", maxVisibleRows_);
        LibCore::ImGuiHelper::OnDrawInputField("moreAboveMark_", moreAboveMark_);
        LibCore::ImGuiHelper::OnDrawInputField("moreBelowMark_", moreBelowMark_);
        LibCore::ImGuiHelper::OnDrawInputField("detailRoot_", detailRoot_);
        LibCore::ImGuiHelper::OnDrawInputField("detailKindHanko_", detailKindHanko_);
        LibCore::ImGuiHelper::OnDrawInputField("detailDateText_", detailDateText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailTitleText_", detailTitleText_);
        LibCore::ImGuiHelper::OnDrawInputField("detailBodyLines_", detailBodyLines_, [this]
        {
            if (ImGui::Button("Add Line"))
            {
                detailBodyLines_.emplace_back();
            }
        });
        LibCore::ImGuiHelper::OnDrawInputField("emptyText_", emptyText_);
        LibCore::ImGuiHelper::OnDrawInputField("kindHankoSprites_", kindHankoSprites_, [this]
        {
            if (ImGui::Button("Add Sprite"))
            {
                kindHankoSprites_.emplace_back();
            }
        });
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::EventBoardNoticePage);
#pragma endregion
