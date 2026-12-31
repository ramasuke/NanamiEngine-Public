#pragma once
#include "Scripts/Core/Game/PathFinding/HeightGridAstar/Multithread/PathFinding_HeightGridAstar_Multithread.h"
#include "Scripts/Core/Game/PathFinding/PathFinding_GridDirections.h"

#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionBase.h"
#include "Scripts/Editor/Npc/Enemy/Behaviour/Action/Enemy_Behaviour_ActionFactory.h"
#include "Data/HeightGridMap/Data_HeightGridMap.h"
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/LibCore/cereal/glm/GlmHelper.h>
#include <cereal/types/base_class.hpp>
#include <cereal/types/polymorphic.hpp>
#include <cereal/types/vector.hpp>

#include <random>
#include "Scripts/Core/Game/StatusParameter/MoveSpeed/MoveSpeed.h"
#include "Scripts/Core/Game/StatusParameter/PrimitiveNvp/PrimitiveNvp.h"

namespace GameCore::Npc::Enemy::Behaviour::Action
{
    // NOTE: 経路探索でスポーン地点周辺をランダムに徘徊する。目標に着いたら少し待って次の目標を選ぶ
    class WanderMove final : public ActionBase
    {
    public:
        WanderMove()           = default;
        ~WanderMove() override = default;

    private:
        TickStatus DoTick(const TickContext& context) override;
        void       DoDrawGui() override;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::HeightGridMap) heightGridMap_;
        [[serialize(0)]] float wanderRadius_        = 10.0f;
        [[serialize(0)]] float waitTimeMin_         = 1.0f;
        [[serialize(0)]] float waitTimeMax_         = 3.0f;
        [[serialize(0)]] StatusParameter::MoveSpeed moveSpeed_ = StatusParameter::MoveSpeed(2.0f);
        [[serialize(0)]] float rotateSpeed_         = 360.0f;
        [[serialize(0)]] float rotateToleranceDeg_  = 5.0f;
        [[serialize(0)]] int   maxPathCellRange_    = 16;
        [[serialize(0)]] float maxClimbAngleDeg_    = 45.0f;
        [[serialize(0)]] float searchIntervalSec_   = 1.0f;
        [[serialize(0)]] int   animationMoveNumber_ = -1;
        [[serialize(0)]] int   animationIdleNumber_ = -1;
        [[serialize(1)]] std::vector<glm::ivec2> directions_ = std::vector<glm::ivec2>(PathFinding::EIGHT_DIRECTIONS.begin(), PathFinding::EIGHT_DIRECTIONS.end());

        enum class State { Idle, Moving };
        State     state_               = State::Idle;
        bool      spawnPosInitialized_ = false;
        glm::vec3 spawnPos_            = {};
        glm::vec3 wanderTarget_        = {};
        float     waitTimer_           = 0.0f;
        float     currentWaitTime_     = 0.0f;

        PathFinding::HeightGridAstar pathFinder_;
        std::mt19937                 rng_{ std::random_device{}() };

#pragma region Serialization Function
    public:
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ActionBase>(this));
            archive(CEREAL_NVP(heightGridMap_));
            archive(CEREAL_NVP(wanderRadius_));
            archive(CEREAL_NVP(waitTimeMin_));
            archive(CEREAL_NVP(waitTimeMax_));
            archive(PRIMITIVE_NVP(moveSpeed_));
            archive(CEREAL_NVP(rotateSpeed_));
            archive(CEREAL_NVP(rotateToleranceDeg_));
            archive(CEREAL_NVP(maxPathCellRange_));
            archive(CEREAL_NVP(maxClimbAngleDeg_));
            archive(CEREAL_NVP(searchIntervalSec_));
            archive(CEREAL_NVP(animationMoveNumber_));
            archive(CEREAL_NVP(animationIdleNumber_));
            archive(CEREAL_NVP(directions_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ActionBase>(this));
            if (version >= 0) archive(CEREAL_NVP(heightGridMap_));
            if (version >= 0) archive(CEREAL_NVP(wanderRadius_));
            if (version >= 0) archive(CEREAL_NVP(waitTimeMin_));
            if (version >= 0) archive(CEREAL_NVP(waitTimeMax_));
            if (version >= 0) archive(PRIMITIVE_NVP(moveSpeed_));
            if (version >= 0) archive(CEREAL_NVP(rotateSpeed_));
            if (version >= 0) archive(CEREAL_NVP(rotateToleranceDeg_));
            if (version >= 0) archive(CEREAL_NVP(maxPathCellRange_));
            if (version >= 0) archive(CEREAL_NVP(maxClimbAngleDeg_));
            if (version >= 0) archive(CEREAL_NVP(searchIntervalSec_));
            if (version >= 0) archive(CEREAL_NVP(animationMoveNumber_));
            if (version >= 0) archive(CEREAL_NVP(animationIdleNumber_));
            if (version >= 1) archive(CEREAL_NVP(directions_));
        }
#pragma endregion
    };

    REGISTER_ENEMY_ACTION_WITH_NAME(WanderMove, "Basic::WanderMove")
}

CEREAL_CLASS_VERSION(GameCore::Npc::Enemy::Behaviour::Action::WanderMove, 1)
