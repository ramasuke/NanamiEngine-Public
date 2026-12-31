#pragma once
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/MagicCasterAvatarStateBase.h"
#include "Scripts/Core/Game/PlayerAvatar/Item/ItemUseAction.h"

namespace GameCore::PlayerAvatar::MagicCaster::State
{
    // NOTE: その場で止まってアイテムを使う。リモートにはステート番号しか届かないので、モーションはステートごとに固定
    class UseItemState final : public MagicCasterAvatarStateBase
    {
    public:
        UseItemState(const MagicCasterAvatarStateArgs& args, MagicCaster::AnimationType animation)
            : MagicCasterAvatarStateBase(args), animation_(animation) {}

    private:
        void DoEnter      () override;
        void DoFixedUpdate() override;
        void DoUpdate     () override;
        void DoExit       () override;

        [[nodiscard]] MagicCaster::AnimationType AnimationType() const override { return animation_; }
        [[nodiscard]] PlayerAvatarControlAcceptance ControlAcceptance() const override { return PlayerAvatarControlAcceptance::Momentary; }

        MagicCaster::AnimationType animation_;
        Item::ItemUseAction        action_;
    };
}
