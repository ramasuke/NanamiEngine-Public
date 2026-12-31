#pragma once
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionFactory.h"
#include <cereal/types/base_class.hpp>
#include <cereal/types/polymorphic.hpp>
#include "Scripts/Core/Game/Damage/Flinch/Game_Damage_FlinchResistance.h"

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    // NOTE: 怯み耐性を超える攻撃を受けたら flinch_secs_ の間 Running を返し続ける
    class Flinch final : public ActionBase
    {
        TickStatus DoTick(const TickContext& context) override;
        void       DoReset() override;
        void       DoDrawGui() override;

        [[serialize(0)]] Damage::FlinchResistance flinchResistance_;
        [[serialize(0)]] int animatorSetParam_ = 0;
        [[serialize(0)]] float flinch_secs_ = 0.6f;
        // NOTE: OnDamage のノックバックを使う敵は、同じ Tick で速度を上書きしてしまうので false にする
        [[serialize(0)]] bool isStopHorizontalMove_ = true;

        bool  isFlinching_ = false;
        float during_secs_ = 0.0f;

    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(flinchResistance_));
            archive(CEREAL_NVP(animatorSetParam_));
            archive(CEREAL_NVP(flinch_secs_));
            archive(CEREAL_NVP(isStopHorizontalMove_));
        }
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0) archive(CEREAL_NVP(flinchResistance_));
            if (version >= 0) archive(CEREAL_NVP(animatorSetParam_));
            if (version >= 0) archive(CEREAL_NVP(flinch_secs_));
            if (version >= 0) archive(CEREAL_NVP(isStopHorizontalMove_));
        }
    };

    REGISTER_ENEMY_ACTION_WITH_NAME(Flinch, "EnemyStatus::Flinch")
}
