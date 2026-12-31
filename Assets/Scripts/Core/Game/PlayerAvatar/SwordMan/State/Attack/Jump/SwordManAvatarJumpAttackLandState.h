#pragma once
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/SwordManAvatarStateBase.h"

namespace GameCore::PlayerAvatar::SwordMan::State
{
    // NOTE: ジャンプ攻撃の着地で叩きつけるステート。攻撃範囲は NormalAttackArea を使う
    class SwordManAvatarJumpAttackLandState final : public SwordManAvatarStateBase
    {
    public:
        explicit SwordManAvatarJumpAttackLandState(const SwordManAvatarStateArgs& args) : SwordManAvatarStateBase(args) {}

    private:
        void DoEnter() override;
        void DoFixedUpdate() override;
        void DoUpdate() override;
        void DoExit() override;

        void TryJumpAttack();

        [[nodiscard]] SwordMan::AnimationType AnimationType() const override { return AnimationType::JumpAttackLand; }
        [[nodiscard]] PlayerAvatarControlAcceptance ControlAcceptance() const override { return PlayerAvatarControlAcceptance::Momentary; }
        void VisitTransitions(ISwordManAvatarTransitionVisitor& visitor) const override;

    private:
        bool isAttacked_ = false;
    };
}
