#pragma once
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/TickStatus/TickStatus.h"
#include <cereal/cereal.hpp>
#include "Scripts/Core/Game/Npc/Enemy/Behaviour/Action/TickContext/Enemy_Behaviour_TickContext.h"

namespace GameCore::Npc::Enemy::Behaviour
{
    constexpr auto ANIMATOR_PARAM_NAME = "State";
    
    class ActionBase
    {
    public:
        virtual ~ActionBase() = default;
        TickStatus Tick(const Action::TickContext& context);
        void Reset();
        void OnDrawGui();

    private:
        // NOTE: Template Method パターン
        virtual TickStatus DoTick(const Action::TickContext& context) = 0;
        virtual void DoReset();
        virtual void DoDrawGui();

        std::uint64_t lastTickIndex_ = 0;
        bool wasRunning_ = false;
        
#pragma region Serialization Function
    public:
        template<class Archive> void save(Archive& archive, const std::uint32_t version) const { }
        template<class Archive> void load(Archive& archive, const std::uint32_t version)       { }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GameCore::Npc::Enemy::Behaviour::ActionBase, 0);
