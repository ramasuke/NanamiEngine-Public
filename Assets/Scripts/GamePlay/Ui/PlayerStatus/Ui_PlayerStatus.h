#pragma once
#include <Engine/Core/Coroutine/Task/Task.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/BlendImageRenderer/BlendImageRenderer.h>
#include <Engine/Module/Component/ImageRenderer/ImageRenderer.h>
#include <Engine/Module/NanamiUI/Slider/NanamiUi_Slider.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Ui_InjuredMask.h"

namespace GameCore::StatusParameter
{
    struct Health;
    struct Stamina;
}

namespace GamePlay::Ui
{
    class PlayerStatus final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        void UpdateHealthBar(
            const GameCore::StatusParameter::Health& maxHealth,
            const GameCore::StatusParameter::Health& health   ) const;
        void OnDamageHealthBar() const;
        void UpdateStaminaBar(
            const GameCore::StatusParameter::Stamina& maxStamina,
            const GameCore::StatusParameter::Stamina& stamina) const;
        void OnIsInjured(bool isInjured) const;

    private:
        Coroutine::Task<void> OnDamagedHealth() const;
        [[nodiscard]] NanamiEngine::Color32 SelectHealthTextColor(float healthRate) const;
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile> SelectHealthGaugeSprite(float healthRate) const;

        [[serialize(10)]] FIELD(NanamiEngine::Module::NanamiUi::Slider) healthBar_;
        // NOTE: 被ダメ時に現在HPの数字を赤くする時間。onDamageHealthBarFrame_ があればフレーム差し替えにも使う
        [[serialize(2)]] float displayOnDamageHealthBarDuration_secs_ = 0.0f;
        [[serialize(2)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) onDamageHealthBarFrame_;
        [[serialize(10)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) healthBarFrame_;

        [[serialize(10)]] FIELD(NanamiEngine::Module::NanamiUi::Slider) staminaBar_;
        [[serialize(10)]] FIELD(NanamiEngine::Module::Component::ImageRenderer) staminaBarFrame_;

        [[serialize(10)]] FIELD(InjuredMaskUI) injuredUiMask_;

        [[serialize(10)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) hpCurrentText_;
        [[serialize(10)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) hpMaxText_;
        // NOTE: HP残量で HealthBar のゲージ画像を切り替える。未設定なら切り替えない
        [[serialize(9)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) healthGaugeNormalSprite_;
        [[serialize(9)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) healthGaugeCautionSprite_;
        [[serialize(9)]] FIELD(NanamiEngine::Module::Asset::SpriteFile) healthGaugeDangerSprite_;
        [[serialize(9)]] float cautionHealthRate_ = 0.5f;
        [[serialize(9)]] float dangerHealthRate_ = 0.25f;
        // NOTE: 現在HPの数字の色。被ダメ中は危険色
        [[serialize(9)]] NanamiEngine::Color32 healthTextNormalColor_  = NanamiEngine::Color32(255, 255, 255);
        [[serialize(9)]] NanamiEngine::Color32 healthTextCautionColor_ = NanamiEngine::Color32(255, 214, 90);
        [[serialize(9)]] NanamiEngine::Color32 healthTextDangerColor_  = NanamiEngine::Color32(255, 96, 80);

        mutable int damageFlashCount_ = 0;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(healthBar_));
            archive(CEREAL_NVP(displayOnDamageHealthBarDuration_secs_));
            archive(CEREAL_NVP(onDamageHealthBarFrame_));
            archive(CEREAL_NVP(healthBarFrame_));
            archive(CEREAL_NVP(staminaBar_));
            archive(CEREAL_NVP(staminaBarFrame_));
            archive(CEREAL_NVP(injuredUiMask_));
            archive(CEREAL_NVP(hpCurrentText_));
            archive(CEREAL_NVP(hpMaxText_));
            archive(CEREAL_NVP(healthGaugeNormalSprite_));
            archive(CEREAL_NVP(healthGaugeCautionSprite_));
            archive(CEREAL_NVP(healthGaugeDangerSprite_));
            archive(CEREAL_NVP(cautionHealthRate_));
            archive(CEREAL_NVP(dangerHealthRate_));
            archive(CEREAL_NVP(healthTextNormalColor_));
            archive(CEREAL_NVP(healthTextCautionColor_));
            archive(CEREAL_NVP(healthTextDangerColor_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 10) archive(CEREAL_NVP(healthBar_));
            if (version >= 6) archive(CEREAL_NVP(displayOnDamageHealthBarDuration_secs_));
            if (version >= 6) archive(CEREAL_NVP(onDamageHealthBarFrame_));
            if (version >= 10) archive(CEREAL_NVP(healthBarFrame_));
            if (version >= 10) archive(CEREAL_NVP(staminaBar_));
            if (version >= 10) archive(CEREAL_NVP(staminaBarFrame_));
            if (version >= 10) archive(CEREAL_NVP(injuredUiMask_));
            if (version >= 10) archive(CEREAL_NVP(hpCurrentText_));
            if (version >= 10) archive(CEREAL_NVP(hpMaxText_));
            if (version >= 9) archive(CEREAL_NVP(healthGaugeNormalSprite_));
            if (version >= 9) archive(CEREAL_NVP(healthGaugeCautionSprite_));
            if (version >= 9) archive(CEREAL_NVP(healthGaugeDangerSprite_));
            if (version >= 9) archive(CEREAL_NVP(cautionHealthRate_));
            if (version >= 9) archive(CEREAL_NVP(dangerHealthRate_));
            if (version >= 9) archive(CEREAL_NVP(healthTextNormalColor_));
            if (version >= 9) archive(CEREAL_NVP(healthTextCautionColor_));
            if (version >= 9) archive(CEREAL_NVP(healthTextDangerColor_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::PlayerStatus, 10);
