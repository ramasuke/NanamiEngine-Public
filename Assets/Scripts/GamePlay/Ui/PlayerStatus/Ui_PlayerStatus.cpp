#include "Ui_PlayerStatus.h"

#include <Engine/Core/Coroutine/Coroutine.h>
#include "Scripts/GamePlay/Ui/GaugeEffects/Ui_GaugeEffects.h"
#include <Engine/Core/Coroutine/Awaitable/WaitForSeconds/Coroutine_WaitForSeconds.h>
#include "Scripts/Core/Game/StatusParameter/Health/Health.h"
#include "Scripts/Core/Game/StatusParameter/Stamina/Stamina.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    void PlayerStatus::UpdateHealthBar(
        const GameCore::StatusParameter::Health& maxHealth,
        const GameCore::StatusParameter::Health& health   ) const
    {
        const float healthRate = health / maxHealth;
        healthBar_->SetValue(healthRate);
        const auto effects = healthBar_->Components().Catch<GaugeEffects>().lock();
        if (const auto gaugeSprite = SelectHealthGaugeSprite(healthRate))
        {
            if (effects)
                effects->ChangeGaugeSprite(gaugeSprite);
            else
                healthBar_->SetGaugeSprite(gaugeSprite);
        }
        if (effects)
            effects->SetPulse(healthGaugeDangerSprite_ && healthRate > 0.0f && healthRate <= dangerHealthRate_);

        if (hpCurrentText_)
        {
            hpCurrentText_->SetText(std::to_string(health.AsPrimitive()));
            hpCurrentText_->SetTextColor(SelectHealthTextColor(healthRate));
        }
        if (hpMaxText_)
            hpMaxText_->SetText("/" + std::to_string(maxHealth.AsPrimitive()));
    }

    NanamiEngine::Color32 PlayerStatus::SelectHealthTextColor(const float healthRate) const
    {
        if (damageFlashCount_ > 0 || healthRate <= dangerHealthRate_)
            return healthTextDangerColor_;
        if (healthRate <= cautionHealthRate_)
            return healthTextCautionColor_;
        return healthTextNormalColor_;
    }

    std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> PlayerStatus::SelectHealthGaugeSprite(const float healthRate) const
    {
        if (healthRate <= dangerHealthRate_ && healthGaugeDangerSprite_)
            return healthGaugeDangerSprite_.get();
        if (healthRate <= cautionHealthRate_ && healthGaugeCautionSprite_)
            return healthGaugeCautionSprite_.get();
        if (healthGaugeNormalSprite_)
            return healthGaugeNormalSprite_.get();
        return nullptr;
    }

    void PlayerStatus::OnDamageHealthBar() const
    {
        Coroutine::StartCoroutine(OnDamagedHealth());
    }

    void PlayerStatus::UpdateStaminaBar(
        const GameCore::StatusParameter::Stamina& maxStamina,
        const GameCore::StatusParameter::Stamina& stamina   ) const
    {
        staminaBar_->SetValue(stamina / maxStamina);
    }

    Coroutine::Task<void> PlayerStatus::OnDamagedHealth() const
    {
        ++damageFlashCount_;
        if (hpCurrentText_)
            hpCurrentText_->SetTextColor(healthTextDangerColor_);

        const bool isSwapFrame = static_cast<bool>(onDamageHealthBarFrame_);
        const auto previewSprite = isSwapFrame ? healthBarFrame_->GetSprite() : std::weak_ptr<NanamiEngine::Module::Asset::SpriteFile>();
        if (isSwapFrame)
            healthBarFrame_->SetSprite(onDamageHealthBarFrame_.get());

        co_await Coroutine::WaitForSeconds(displayOnDamageHealthBarDuration_secs_);

        if (isSwapFrame)
            healthBarFrame_->SetSprite(previewSprite);
        --damageFlashCount_;
        if (hpCurrentText_)
            hpCurrentText_->SetTextColor(SelectHealthTextColor(healthBar_->GetValue()));
    }

    void PlayerStatus::OnIsInjured(const bool isInjured) const
    {
        if (injuredUiMask_) injuredUiMask_->SetActive(isInjured);
    }

    void PlayerStatus::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("healthBar_", healthBar_);
        LibCore::ImGuiHelper::OnDrawInputField("displayOnDamageHealthBarDuration_secs_", displayOnDamageHealthBarDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("onDamageHealthBarFrame_", onDamageHealthBarFrame_);
        LibCore::ImGuiHelper::OnDrawInputField("healthBarFrame_", healthBarFrame_);
        LibCore::ImGuiHelper::OnDrawInputField("staminaBar_", staminaBar_);
        LibCore::ImGuiHelper::OnDrawInputField("staminaBarFrame_", staminaBarFrame_);
        LibCore::ImGuiHelper::OnDrawInputField("injuredUiMask_", injuredUiMask_);
        LibCore::ImGuiHelper::OnDrawInputField("hpCurrentText_", hpCurrentText_);
        LibCore::ImGuiHelper::OnDrawInputField("hpMaxText_", hpMaxText_);
        LibCore::ImGuiHelper::OnDrawInputField("healthGaugeNormalSprite_", healthGaugeNormalSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("healthGaugeCautionSprite_", healthGaugeCautionSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("healthGaugeDangerSprite_", healthGaugeDangerSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("cautionHealthRate_", cautionHealthRate_);
        LibCore::ImGuiHelper::OnDrawInputField("dangerHealthRate_", dangerHealthRate_);
        LibCore::ImGuiHelper::OnDrawInputField("healthTextNormalColor_", healthTextNormalColor_);
        LibCore::ImGuiHelper::OnDrawInputField("healthTextCautionColor_", healthTextCautionColor_);
        LibCore::ImGuiHelper::OnDrawInputField("healthTextDangerColor_", healthTextDangerColor_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::PlayerStatus);
#pragma endregion
