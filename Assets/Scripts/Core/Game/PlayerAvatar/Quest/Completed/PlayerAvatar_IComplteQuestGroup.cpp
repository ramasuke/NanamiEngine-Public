#include "PlayerAvatar_IComplteQuestGroup.h"

#include "Scripts/Core/Game/PlayerAvatar/Quest/PlayerAvatar_ITakeableQuest.h"

namespace GameCore::PlayerAvatar::Quest
{
    void ICompleteQuestGroup::CompleteTakenQuest(const ITakeableQuest& quest)
    {
        CompleteQuest(quest.QuestType());
    }
}
