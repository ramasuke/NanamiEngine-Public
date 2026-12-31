#pragma once
#include "SwordManAvatarInput.h"
#include "SwordManAvatarStateAction.h"
#include "Scripts/Core/Game/PlayerAvatar/SwordMan/State/SwordManAvatarStateType.h"
#include "Scripts/Core/Game/PlayerAvatar/State/Transition/PlayerAvatarStateTransition.h"

namespace GameCore::PlayerAvatar::SwordMan
{
    using ISwordManAvatarTransitionVisitor =
        IPlayerAvatarTransitionVisitor<SwordManAvatarStateType, SwordManAvatarInput, SwordManAvatarStateAction>;
}
