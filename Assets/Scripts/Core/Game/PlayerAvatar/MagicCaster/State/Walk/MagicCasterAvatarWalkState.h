#pragma once
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/MagicCasterAvatarStateBase.h"

namespace GameCore::PlayerAvatar::MagicCaster::State
{
    class WalkState final : public MagicCasterAvatarStateBase
    {
    public:
        explicit WalkState(const MagicCasterAvatarStateArgs& args) : MagicCasterAvatarStateBase(args) {}

    private:
        void DoEnter      () override;
        void DoUpdate     () override;
        void DoFixedUpdate() override;
        void DoExit       () override;
        [[nodiscard]] MagicCaster::AnimationType AnimationType() const override { return Status().IsInjured() ? AnimationType::InjuredWalk : AnimationType::Walk; }
        [[nodiscard]] PlayerAvatarControlAcceptance ControlAcceptance() const override { return PlayerAvatarControlAcceptance::Accept; }
        void VisitTransitions(IMagicCasterAvatarTransitionVisitor& visitor) const override;

        FootstepLatch footstep_;
    };
}
