#pragma once
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Friendly/Behaviour/Action/Friendly_Behaviour_ActionFactory.h"
#include <Engine/LibCore/cereal/glm/GlmHelper.h>

namespace GameCore::Npc::Friendly::Behaviour::Action
{
    class SetRotation final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        void       DoDrawGui() override;

        glm::vec3 lookAtDirection_ = {};
        
#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(lookAtDirection_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(lookAtDirection_));
        }
#pragma endregion
    };
    
    REGISTER_FRIENDLY_ACTION_WITH_NAME(SetRotation, "NpcStatus::Transform::LookAtY")
}
CEREAL_CLASS_VERSION(GameCore::Npc::Friendly::Behaviour::Action::SetRotation, 0)
