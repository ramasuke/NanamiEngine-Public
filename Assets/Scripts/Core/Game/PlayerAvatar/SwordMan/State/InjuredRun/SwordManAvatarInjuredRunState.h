#pragma once
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/SwordManAvatarStateBase.h"

namespace GameCore::PlayerAvatar::SwordMan::State
{
    class SwordManAvatarInjuredRunState final : public SwordManAvatarStateBase
    {
    public:
        explicit SwordManAvatarInjuredRunState(const SwordManAvatarStateArgs& args) : SwordManAvatarStateBase(args) {}

    private:
        void DoEnter      () override;
        void DoFixedUpdate() override;
        void DoUpdate     () override;
        void DoExit       () override;
        [[nodiscard]] SwordMan::AnimationType AnimationType() const override { return AnimationType::InjuredRun; }
        [[nodiscard]] PlayerAvatarControlAcceptance ControlAcceptance() const override { return PlayerAvatarControlAcceptance::Accept; }
        void VisitTransitions(ISwordManAvatarTransitionVisitor& visitor) const override;

    private:
        MoveSpeedRamp moveSpeed_;
        FootstepLatch footstep_;
    };
}
