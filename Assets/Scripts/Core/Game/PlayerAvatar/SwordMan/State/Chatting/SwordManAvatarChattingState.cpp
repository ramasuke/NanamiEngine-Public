#include "SwordManAvatarChattingState.h"

#include "Scripts/GamePlay/PlayerAvatar/InteractableArea/InteractableArea.h"
#include "Scripts/Core/Game/PlayerAvatar/Interactable/IPlayerInteractable.h"

namespace GameCore::PlayerAvatar::SwordMan::State
{
    void SwordManAvatarChattingState::DoEnter()
    {
        const auto target = InteractableArea().CatchInteractTarget().lock();
        OnChangeState(SwordManAvatarStateType::Idle);
        if (target)
        {
            target->OnInteract();
        }
    }

    void SwordManAvatarChattingState::DoFixedUpdate()
    {

    }

    void SwordManAvatarChattingState::DoUpdate()
    {

    }

    void SwordManAvatarChattingState::DoExit()
    {

    }
}
