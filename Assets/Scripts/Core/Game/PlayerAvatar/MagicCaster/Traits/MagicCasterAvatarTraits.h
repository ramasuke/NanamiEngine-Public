#pragma once
#include "Scripts/Core/Game/PlayerAvatar/Animator/PlayerAvatarAnimator.h"
#include "Scripts/Core/Game/PlayerAvatar/CameraGroup/PlayerAvatarCameraGroupBase.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/MagicCasterAvatarStateBase.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/Status/MagicCasterAvatarStatus.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/Animation/MagicCasterAvatarAnimation.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/InputAction/MagicCasterAvatarInputAction.h"
#include "Scripts/Core/Game/PlayerAvatar/MagicCaster/State/MagicCasterAvatarStateMachine.h"

namespace GameCore::PlayerAvatar::MagicCaster
{
    struct MagicCasterAvatarTraits final
    {
        using Animator     = PlayerAvatarAnimator<AnimationType>;
        using Status       = MagicCasterAvatarStatus;
        using StateMachine = MagicCasterAvatarStateMachine;
        using State        = MagicCasterAvatarStateBase;
        using InputAction  = MagicCasterAvatarInputAction;
        using CameraGroup  = PlayerAvatarCameraGroupBase;

        static constexpr auto STATUS_SAVE_FILE_PATH = "PlayerAvatar/MagicCasterStatus";

        static std::unique_ptr<StateMachine> CreateStateMachine(
          const std::shared_ptr<MagicCasterAvatarStatus     >& status
        , const std::shared_ptr<MagicCasterAvatarInputAction>& input
        , const std::shared_ptr<GamePlay::PlayerAvatar::MagicCaster::MagicCasterAvatar>& playerAvatar
        , const std::weak_ptr<PlayerAvatarCameraGroupBase>& cameraGroup
        , bool isEnable);
    };
}
