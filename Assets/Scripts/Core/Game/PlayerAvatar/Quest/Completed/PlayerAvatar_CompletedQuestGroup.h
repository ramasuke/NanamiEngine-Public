#pragma once
#include <functional>
#include <string>
#include <unordered_set>

#include "Scripts/Core/Game/PlayerAvatar/Quest/PlayerAvatar_QuestType.h"

// NOTE: Source - https://stackoverflow.com/a/35304501
//       Posted by user3080602, modified by community. See post 'Timeline' for change history
//       Retrieved 2026-04-23, License - CC BY-SA 3.0

namespace std {
    template <> struct hash<GameCore::PlayerAvatar::QuestType> {
        size_t operator() (const GameCore::PlayerAvatar::QuestType &t) const noexcept { return size_t(t); }
    };
}


namespace GameCore::PlayerAvatar::Quest
{
    static constexpr auto COMPLETED_QUEST_SAVE_KEY = "CompletedQuests";
    static constexpr auto COMPLETED_BOARD_QUEST_SAVE_KEY = "CompletedBoardQuests";
    
    class CompletedQuestGroup final
    {
    public:
        explicit CompletedQuestGroup();

        void Subscribe(const QuestType& completeQuest);
        [[nodiscard]] bool CheckCompleted(const QuestType& quest) const;
        // NOTE: QuestType は週ごとに使い回すため、掲示板の依頼は BoardQuest の guid で残す
        void SubscribeBoardQuest(const std::string& boardQuestGuid);
        [[nodiscard]] bool CheckBoardQuestCompleted(const std::string& boardQuestGuid) const;

        // NOTE: 保存されている内容で上書きする。保存していない達成は消える
        void Reload();
        void Save() const;

    private:
        std::unordered_set<QuestType>   completedQuests_;
        std::unordered_set<std::string> completedBoardQuests_;
    };
}
