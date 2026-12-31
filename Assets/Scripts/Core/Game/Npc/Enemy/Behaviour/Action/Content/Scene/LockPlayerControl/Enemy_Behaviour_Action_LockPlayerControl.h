#pragma once
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionFactory.h"
#include <cereal/types/base_class.hpp>
#include <cereal/types/polymorphic.hpp>

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    // NOTE: 演出のあいだ全ピアのプレイヤー操作を止める
    class LockPlayerControl final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;

    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ActionBase>(this));
        }
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ActionBase>(this));
        }
    };

    REGISTER_ENEMY_ACTION_WITH_NAME(LockPlayerControl, "Scene::LockPlayerControl")
}
