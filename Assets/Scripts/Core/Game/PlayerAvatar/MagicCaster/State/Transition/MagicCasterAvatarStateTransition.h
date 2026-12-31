#pragma once
#include <cstdint>

#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/MagicCasterAvatarStateType.h"
#include "Scripts/Core/Game/PlayerAvatar/State/Transition/PlayerAvatarStateTransition.h"

namespace GameCore::PlayerAvatar::MagicCaster
{
    enum class MagicCasterAvatarInput : uint8_t
    {
        Move,
        Run,
        Jump,
        Chat,
        AvoidRolling,
    };

    enum class MagicCasterAvatarStateAction : uint8_t
    {
        Move,
        LockOn,
        LockOnRelease,
        CycleItem,
        UseItem,
    };

    class IMagicCasterAvatarTransitionVisitor
        : public IPlayerAvatarTransitionVisitor<MagicCasterAvatarStateType, MagicCasterAvatarInput, MagicCasterAvatarStateAction>
    {
    public:
        // NOTE: 基本魔法か持ち込み枠の詠唱へ移る。isBasicSpellUsable は表示用で、撃てるかどうかは枠ごとに判定する
        virtual void Cast(bool isBasicSpellUsable) {}
    };
}
