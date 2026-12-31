#pragma once
#include "Scripts/Core/Game/PlayerAvatar/IPlayerAvatar.h"

namespace NanamiEngine::Module::GameObject
{
    class IGameObject;
}

namespace NanamiEngine::Module::Component
{
    class RigidBody;
    class Animator;
}

namespace GamePlay::Ui
{
    class NpcChatting;
}

namespace GameCore::PlayerAvatar
{
    class PlayerAvatarCameraGroupBase;
}

namespace GameCore::PlayerAvatar
{
    class IPlayerAvatarStateContext
    {
    public:
        virtual ~IPlayerAvatarStateContext() = default;

        [[nodiscard]] virtual std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> PlayerAvatarObject       () const = 0;
        [[nodiscard]] virtual NanamiEngine::Module::Component::RigidBody                 &   PlayerAvatarRigidBody    () const = 0;
        [[nodiscard]] virtual NanamiEngine::Module::GameObject::Transform                &   PlayerAvatarTransform    () const = 0;
        [[nodiscard]] virtual GamePlay::Ui::NpcChatting            &   NpcChattingUi            () const = 0;
        [[nodiscard]] virtual PlayerAvatarCameraGroupBase          &   CameraGroup              () const = 0;
        [[nodiscard]] virtual GamePlay::PlayerAvatar::InteractableArea&   InteractableArea            () const = 0;
        [[nodiscard]] virtual GamePlay::PlayerAvatar::WakeUpArea   &   WakeUpArea               () const = 0;
        [[nodiscard]] virtual const glm::vec3&                         PlayerAvatarFeatStepPos  () const = 0;
        [[nodiscard]] virtual float                                    GroundCheckRadius        () const = 0;
        [[nodiscard]] virtual float                                    GroundCheckUpOffset      () const = 0;
        [[nodiscard]] virtual float                                    GroundCheckDistance      () const = 0;
        [[nodiscard]] virtual float                                    MaxWalkableSlope_deg     () const = 0;
        [[nodiscard]] virtual float                                    SlopeCheckRadius         () const = 0;
        [[nodiscard]] virtual float                                    SlopeCheckUpOffset       () const = 0;
        [[nodiscard]] virtual float                                    SlopeCheckDistance       () const = 0;

        // NOTE: PlayerAvatarObject に付いている Animator
        [[nodiscard]] NanamiEngine::Module::Component::Animator& PlayerAvatarAnimator() const;
    };
}
