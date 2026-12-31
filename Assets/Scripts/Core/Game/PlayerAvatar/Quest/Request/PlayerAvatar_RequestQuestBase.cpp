#include "PlayerAvatar_RequestQuestBase.h"

#include <algorithm>

#include "Scripts/Core/Game/PlayerAvatar/Quest/Completed/PlayerAvatar_IComplteQuestGroup.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::PlayerAvatar::Quest::Request
{
    RequestQuestBase:: RequestQuestBase() = default;
    RequestQuestBase::~RequestQuestBase()
    {
        subscription_.Dispose();
    }

    void RequestQuestBase::StartQuest(const QuestContext& context)
    {
        records_ = &context.records;
        const int current = CurrentRecord(context.records);
        // NOTE: ロードし直した受注中の依頼は、受注したときの基準をそのまま使う
        if (!startRecord_)
            startRecord_ = current;

        subscription_.Dispose();
        auto& completedQuests = context.completedQuests;
        subscription_ = ObserveRecord(context.records).Subscribe([this, &completedQuests](const int currentRecord)
        {
            CheckComplete(currentRecord, completedQuests);
        });

        // NOTE: requiredCount_ が 0 以下の依頼書でもすぐ終わるように
        CheckComplete(current, completedQuests);
    }

    int RequestQuestBase::Progress() const
    {
        if (!records_ || !startRecord_)
            return 0;
        return (std::max)(0, CurrentRecord(*records_) - *startRecord_);
    }

    void RequestQuestBase::CheckComplete(const int currentRecord, ICompleteQuestGroup& completedQuests)
    {
        if (!startRecord_ || currentRecord - *startRecord_ < requiredCount_)
            return;

        // WARNING: CompleteQuest の中で this が破棄されるので、以降 this に触れない
        subscription_.Dispose();
        completedQuests.CompleteTakenQuest(*this);
    }

    void RequestQuestBase::OnDrawGui()
    {
        DrawRewardGui();
        LibCore::ImGuiHelper::OnDrawEnumField("questType_", questType_, QUEST_TYPE_NAMES, PlayerAvatar::ToString);
        LibCore::ImGuiHelper::OnDrawInputField("requiredCount_", requiredCount_);
        requiredCount_ = (std::max)(requiredCount_, 1);
        LibCore::ImGuiHelper::OnDrawInputField("repeatable_", repeatable_);
        DoDrawGui();

        if (startRecord_)
            ImGui::Text("Progress: %d / %d", Progress(), requiredCount_);
    }
}

NANAMI_REGISTER_POLYMORPHIC_RELATION(GameCore::PlayerAvatar::Quest::ITakeableQuest, GameCore::PlayerAvatar::Quest::Request::RequestQuestBase);
