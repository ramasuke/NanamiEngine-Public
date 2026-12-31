#pragma once
#include "Scripts/Core/Game/PlayerAvatar/State/Context/IPlayerAvatarStateContext.h"

namespace GameCore::PlayerAvatar::State
{
    struct PlayerAvatarStateCondition
    {
        explicit PlayerAvatarStateCondition(const std::shared_ptr<IPlayerAvatarStateContext>& stateContext);
        
        [[nodiscard]] bool IsGround    () const;
        [[nodiscard]] bool IsGround    (float radius) const;
        [[nodiscard]] bool IsInteractable () const;
        [[nodiscard]] bool CanWakeUp   () const;
        [[nodiscard]] bool CanUseCannon() const;
        
    private:
        const std::shared_ptr<IPlayerAvatarStateContext> stateContext_;
    };
}
