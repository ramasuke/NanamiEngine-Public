#pragma once
#include <array>
#include <cstdint>
#include <string>

#include <glm/vec3.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/BlendImageRenderer/BlendImageRenderer.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Start/IStartable.h>
#include <Engine/Module/LifeCycleCallback/Update/IUpdatable.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>

namespace GamePlay::Ui
{
    class TitleScreenUi final : public NanamiEngine::Module::Component::ComponentBase,
                                public NanamiEngine::Module::LifeCycleCallback::IStartable,
                                public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        static constexpr int START_INDEX    = 0;
        static constexpr int SETTINGS_INDEX = 1;
        static constexpr int EXIT_INDEX     = 2;
        static constexpr int MENU_COUNT     = 3;

        void SkipIntro();
        void ShowMenu();
        void HideMenu();
        void SetSelection(int index);
        void SetStartLabel(const std::string& label) const;
        void SetCovered(bool isCovered);

        [[nodiscard]] bool IsIntroFinished() const { return phase_ != Phase::Intro; }
        [[nodiscard]] bool IsMenuReady() const { return phase_ == Phase::Menu && menuElapsed_secs_ >= menuInputGuard_secs_; }
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::NanamiUi::Button> MenuButton(int index) const;

    private:
        enum class Phase : std::uint8_t
        {
            Intro,
            PressWaiting,
            Menu,
        };

        void OnStart () override;
        void OnUpdate() override;

        void ApplyIntro() const;
        void ApplyPress(float deltaSecs);
        void ApplyMenu(float deltaSecs);
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::NanamiUi::TextRenderer> MenuText(int index) const;

        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) veil_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) logo_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) pressText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) pressDeco_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) startText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) exitText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::Button) startButton_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::Button) exitButton_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) selectBand_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) moveHintTag_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) moveHintText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) confirmHintTag_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) confirmHintText_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) settingsText_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::NanamiUi::Button) settingsButton_;

        [[serialize(0)]] float veilOpen_secs_ = 2.2f;
        [[serialize(0)]] float logoDelay_secs_ = 1.4f;
        [[serialize(0)]] float logoFade_secs_ = 1.8f;
        [[serialize(0)]] float pressDelay_secs_ = 3.2f;
        [[serialize(0)]] float pressFade_secs_ = 0.8f;
        
        [[serialize(0)]] float pressPulsePeriod_secs_ = 2.6f;
        [[serialize(0)]] float pressPulseMinRate_ = 0.35f;
        [[serialize(0)]] float menuFade_secs_ = 0.3f;
        [[serialize(0)]] float menuStagger_secs_ = 0.07f;
        [[serialize(0)]] float menuSlide_px_ = 24.0f;
        [[serialize(0)]] float menuInputGuard_secs_ = 0.2f;
        [[serialize(0)]] float bandFollowRate_ = 18.0f;
        [[serialize(0)]] float unselectedTextRate_ = 0.62f;
        [[serialize(1)]] float coverFade_secs_ = 0.2f;

        Phase phase_ = Phase::Intro;
        float introElapsed_secs_ = 0.0f;
        float pressElapsed_secs_ = 0.0f;
        float menuElapsed_secs_ = 0.0f;
        
        float menuRate_ = 0.0f;
        bool isMenuShown_ = false;
        int selection_ = START_INDEX;
        std::array<glm::vec3, MENU_COUNT> menuBasePos_{};
        glm::vec3 bandBasePos_ = glm::vec3(0.0f);
        float bandOffsetY_ = 0.0f;
        
        float bandY_ = 0.0f;
        bool isCovered_ = false;
        
        float coverRate_ = 0.0f;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(veil_));
            archive(CEREAL_NVP(logo_));
            archive(CEREAL_NVP(pressText_));
            archive(CEREAL_NVP(pressDeco_));
            archive(CEREAL_NVP(startText_));
            archive(CEREAL_NVP(exitText_));
            archive(CEREAL_NVP(startButton_));
            archive(CEREAL_NVP(exitButton_));
            archive(CEREAL_NVP(selectBand_));
            archive(CEREAL_NVP(moveHintTag_));
            archive(CEREAL_NVP(moveHintText_));
            archive(CEREAL_NVP(confirmHintTag_));
            archive(CEREAL_NVP(confirmHintText_));
            archive(CEREAL_NVP(veilOpen_secs_));
            archive(CEREAL_NVP(logoDelay_secs_));
            archive(CEREAL_NVP(logoFade_secs_));
            archive(CEREAL_NVP(pressDelay_secs_));
            archive(CEREAL_NVP(pressFade_secs_));
            archive(CEREAL_NVP(pressPulsePeriod_secs_));
            archive(CEREAL_NVP(pressPulseMinRate_));
            archive(CEREAL_NVP(menuFade_secs_));
            archive(CEREAL_NVP(menuStagger_secs_));
            archive(CEREAL_NVP(menuSlide_px_));
            archive(CEREAL_NVP(menuInputGuard_secs_));
            archive(CEREAL_NVP(bandFollowRate_));
            archive(CEREAL_NVP(unselectedTextRate_));
            archive(CEREAL_NVP(settingsText_));
            archive(CEREAL_NVP(settingsButton_));
            archive(CEREAL_NVP(coverFade_secs_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(veil_));
            if (version >= 0) archive(CEREAL_NVP(logo_));
            if (version >= 0) archive(CEREAL_NVP(pressText_));
            if (version >= 0) archive(CEREAL_NVP(pressDeco_));
            if (version >= 0) archive(CEREAL_NVP(startText_));
            if (version >= 0) archive(CEREAL_NVP(exitText_));
            if (version >= 0) archive(CEREAL_NVP(startButton_));
            if (version >= 0) archive(CEREAL_NVP(exitButton_));
            if (version >= 0) archive(CEREAL_NVP(selectBand_));
            if (version >= 0) archive(CEREAL_NVP(moveHintTag_));
            if (version >= 0) archive(CEREAL_NVP(moveHintText_));
            if (version >= 0) archive(CEREAL_NVP(confirmHintTag_));
            if (version >= 0) archive(CEREAL_NVP(confirmHintText_));
            if (version >= 0) archive(CEREAL_NVP(veilOpen_secs_));
            if (version >= 0) archive(CEREAL_NVP(logoDelay_secs_));
            if (version >= 0) archive(CEREAL_NVP(logoFade_secs_));
            if (version >= 0) archive(CEREAL_NVP(pressDelay_secs_));
            if (version >= 0) archive(CEREAL_NVP(pressFade_secs_));
            if (version >= 0) archive(CEREAL_NVP(pressPulsePeriod_secs_));
            if (version >= 0) archive(CEREAL_NVP(pressPulseMinRate_));
            if (version >= 0) archive(CEREAL_NVP(menuFade_secs_));
            if (version >= 0) archive(CEREAL_NVP(menuStagger_secs_));
            if (version >= 0) archive(CEREAL_NVP(menuSlide_px_));
            if (version >= 0) archive(CEREAL_NVP(menuInputGuard_secs_));
            if (version >= 0) archive(CEREAL_NVP(bandFollowRate_));
            if (version >= 0) archive(CEREAL_NVP(unselectedTextRate_));
            if (version >= 1) archive(CEREAL_NVP(settingsText_));
            if (version >= 1) archive(CEREAL_NVP(settingsButton_));
            if (version >= 1) archive(CEREAL_NVP(coverFade_secs_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::TitleScreenUi, 1);
