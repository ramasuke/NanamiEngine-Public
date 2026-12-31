#pragma once
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionFactory.h"

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    class Random final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        void DoDrawGui() override;

        int successRate_ = 50; // 0〜100 の百分率で表した成功率

#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(successRate_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(successRate_));
        }
#pragma endregion
    };

    REGISTER_ENEMY_ACTION_WITH_NAME(Random, "Other::Random")
}

CEREAL_CLASS_VERSION(GameCore::Npc::Enemy::Behaviour::Action::Random, 0)
