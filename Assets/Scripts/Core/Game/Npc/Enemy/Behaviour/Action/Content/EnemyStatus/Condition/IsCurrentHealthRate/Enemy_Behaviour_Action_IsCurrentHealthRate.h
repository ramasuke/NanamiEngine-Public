#pragma once
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionFactory.h"

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    class IsCurrentHealthRate final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        void       DoDrawGui() override;

        float rate_ = 50.0f;

#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(rate_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0)
                archive(CEREAL_NVP(rate_));
        }
#pragma endregion
    };

    REGISTER_ENEMY_ACTION_WITH_NAME(IsCurrentHealthRate, "EnemyStatus::Condition::IsCurrentHealthRate")
}

CEREAL_CLASS_VERSION(GameCore::Npc::Enemy::Behaviour::Action::IsCurrentHealthRate, 0)
