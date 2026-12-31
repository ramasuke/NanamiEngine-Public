#pragma once
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionFactory.h"
#include "Scripts/Core/Game/PlayerAvatar/Quest/PlayerAvatar_ITakeableQuest.h"
#include <cereal/types/memory.hpp>
#include <cereal/types/polymorphic.hpp>

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    class TryQuest final : public ActionBase 
    {
        TickStatus DoTick(const TickContext& context) override;
        void       DoDrawGui() override;

        
        std::shared_ptr<PlayerAvatar::Quest::ITakeableQuest> quest_;
        
#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(quest_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0) archive(CEREAL_NVP(quest_));
        }
#pragma endregion
    };
    
    REGISTER_FRIENDLY_ACTION_WITH_NAME(TryQuest, "PlayerStatus::Quest::TryGiveQuest")
}
