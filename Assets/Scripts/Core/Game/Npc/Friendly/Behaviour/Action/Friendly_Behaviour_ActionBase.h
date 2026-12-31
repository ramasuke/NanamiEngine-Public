#pragma once
#include <cstdint>

#include <Engine/Core/Coroutine/Task/Task.h>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/TickStatus/Friendly_Behaviour_TickStatus.h"
#include <cereal/cereal.hpp>
#include <cereal/types/polymorphic.hpp>
#include "Scripts/Core/Game/Npc/Friendly/Behaviour/Action/TickContext/Friendly_Behaviour_TickContext.h"

namespace GameCore
{
    class IPlayerAvatar;
}

namespace GameCore::Npc::Friendly::Behaviour
{
    constexpr auto ANIMATOR_PARAM_NAME = "State";
    
    class ActionBase
    {
    public:
        virtual ~ActionBase() = default;
        TickStatus Tick(const Action::TickContext& context);
        void OnDrawGui();

    private:
        // NOTE: Template Method パターン
        virtual TickStatus DoTick(const Action::TickContext& context) = 0;
        virtual void DoDrawGui();

    protected:
        // NOTE: サンドボックスパターン
        [[nodiscard]] std::shared_ptr<IPlayerAvatar> GetPlayerAvatar() const;
        
#pragma region Serialization Function
    public:
        template<class Archive> void save(Archive& archive, const std::uint32_t version) const { }
        template<class Archive> void load(Archive& archive, const std::uint32_t version)       { }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GameCore::Npc::Friendly::Behaviour::ActionBase, 0);