#include "PlayerAvatar_StatusPresenterBase.h"

#include "Scripts/Core/Game/PlayerAvatar/Status/IPlayerAvatarStatus.h"
#include "Scripts/GamePlay/Ui/PlayerStatus/Ui_PlayerStatus.h"
#include "Scripts/Core/Game/PlayerAvatar/Status/Event/PlayerAvatar_IStatusEvent.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::PlayerAvatar
{
    void StatusPresenterBase::Initialize(
        const Ui::PlayerStatus& playerStatusView,
        const GameCore::PlayerAvatar::IPlayerAvatarStatus& playerStatusModel)
    {
        SubscribeModelEventToView(playerStatusView, playerStatusModel);
    }

    void StatusPresenterBase::SubscribeModelEventToView(
        const Ui::PlayerStatus& view,
        const GameCore::PlayerAvatar::IPlayerAvatarStatus& model)
    {
        view.UpdateHealthBar(model.MaxHealth(), model.Health());
        model.OnChangeHealth().Subscribe([&](const GameCore::StatusParameter::Health currentHealth)
            {
                view.UpdateHealthBar(model.MaxHealth(), currentHealth);
            }).AddTo(this);
        model.Event().OnDamage().Subscribe([&view](GameCore::StatusParameter::Health) { view.OnDamageHealthBar(); }).AddTo(this);
        
        model.Stamina().Subscribe([&](const GameCore::StatusParameter::Stamina currentStamina)
            {
                view.UpdateStaminaBar(model.MaxStamina(), currentStamina);
            }).AddTo(this);

        view.OnIsInjured(model.IsInjured());
        model.OnBecomeInjured().Subscribe([&view](NanamiEngine::R4::Unit) { view.OnIsInjured(true); }).AddTo(this);
        model.OnRecoverFromInjured().Subscribe([&view](NanamiEngine::R4::Unit) { view.OnIsInjured(false); }).AddTo(this);
    }

    void StatusPresenterBase::OnDrawGui()
    {
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::PlayerAvatar::StatusPresenterBase);
#pragma endregion
