#pragma once
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionBase.h"
#include <Engine/Core/Object/Field/Field.h>
#include "Data/NpcChatText/Data_NpcChat.h"
#include "Scripts/Editor/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionFactory.h"

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    class ImplementChat final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        Coroutine::Task<void> ChatAsync(TickContext context);

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::NpcChat) chatData_;
        bool isChatting_            = false;
        bool isFinishedChat_        = false;
        bool isPreviewTickChatting_ = false;
        
#pragma region Serialization Function
    public:
        void DoDrawGui() override;
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ActionBase>(this));
            archive(chatData_);
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0) archive(chatData_);
        }
#pragma endregion
    };

    REGISTER_FRIENDLY_ACTION_WITH_NAME(ImplementChat, "NpcStatus::Chat::Chat")
}

CEREAL_CLASS_VERSION(GameCore::Npc::Friendly::Behaviour::Action::ImplementChat, 0)
