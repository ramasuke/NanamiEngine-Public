#pragma once
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionFactory.h"

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    class SetEnableShowChatIcon final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        

        [[serialize(0)]] bool isShow_ = false;
        [[serialize(1)]] bool chattableIcon_ = false; 
        [[serialize(1)]] bool chattingIcon_  = false; 
        [[serialize(1)]] bool surpriseIcon_  = false; 
        
        
#pragma region Serialization Function
    public:
        void DoDrawGui() override;
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ActionBase>(this));
            archive(isShow_);
            archive(chattableIcon_);
            archive(chattingIcon_);
            archive(surpriseIcon_);
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0) archive(isShow_);
            if (version >= 1) archive(chattableIcon_);
            if (version >= 1) archive(chattingIcon_);
            if (version >= 1) archive(surpriseIcon_);
        }
#pragma endregion
    };

    REGISTER_FRIENDLY_ACTION_WITH_NAME(SetEnableShowChatIcon, "NpcStatus::ChatIcon::SetEnableShowChatIcon")
}

CEREAL_CLASS_VERSION(GameCore::Npc::Friendly::Behaviour::Action::SetEnableShowChatIcon, 1)
