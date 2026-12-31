#include "Enemy_Behaviour_Action_CheckCompleteQuest.h"

#include "Scripts/Core/Game/PlayerAvatar/Quest/PlayerAvatar_IQuestGroup.h"
#include "Scripts/Core/Game/PlayerAvatar/Quest/Completed/PlayerAvatar_CompletedQuestGroup.h"
#include "Scripts/Core/Game/PlayerAvatar/Quest/Completed/PlayerAvatar_IComplteQuestGroup.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GameCore::Npc::Enemy::Behaviour
{
    TickStatus Action::CheckCompleteQuest::DoTick(
        const TickContext& context)
    {
        const auto isCompleted = context.PlayerCompleteQuest().CheckCompleted(questType_);

        return isCompleted ? TickStatus::Success : TickStatus::Failure;
    }

    void Action::CheckCompleteQuest::DoDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawEnumField(
            "Quest Type",
            questType_,
            PlayerAvatar::QUEST_TYPE_NAMES,
            PlayerAvatar::ToString
        );
    }    
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(GameCore::Npc::Enemy::Behaviour::Action::CheckCompleteQuest, GameCore::Npc::Enemy::Behaviour::ActionBase);
#pragma endregion
