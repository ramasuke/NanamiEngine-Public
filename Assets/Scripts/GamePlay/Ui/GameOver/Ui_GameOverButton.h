#pragma once
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Color/Color32.h>
#include <Engine/Module/Component/BlendImageRenderer/BlendImageRenderer.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/LifeCycleCallback/Awake/IAwakable.h>
#include <Engine/Module/NanamiUI/Button/NanamiUi_Button.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>

namespace GamePlay::Ui
{
    // NOTE: ゲームオーバー画面の選択肢1枚。選ばれると縁の焼けた絵に替わり熾火が脈打つ
    class GameOverButton final : public NanamiEngine::Module::Component::ComponentBase,
                                 public NanamiEngine::Module::LifeCycleCallback::IAwakable
    {
    public:
        // NOTE: appearRate は 0 で見えず、1 で出切った状態
        void SetAppearRate(float appearRate);
        void SetHighlighted(bool isHighlighted);
        void Tick(float deltaSecs);

        [[nodiscard]] NanamiEngine::R4::Observable<NanamiEngine::Module::NanamiUi::MouseState> OnClick() const;
        [[nodiscard]] NanamiEngine::R4::Observable<NanamiEngine::R4::Unit> OnHover() const;

    private:
        void OnAwake() override;
        void Apply() const;

        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) plate_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) plateLit_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) ember_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) label_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) labelShadow_;
        [[serialize(0)]] NanamiEngine::Color32 labelColor_ = NanamiEngine::Color32(188, 196, 204);
        [[serialize(0)]] NanamiEngine::Color32 labelLitColor_ = NanamiEngine::Color32(255, 232, 198);
        [[serialize(0)]] float highlightFadeSecs_ = 0.12f;
        [[serialize(0)]] float emberPulseHz_ = 0.8f;
        [[serialize(0)]] int emberMinBlendRate_ = 110;
        [[serialize(0)]] int emberMaxBlendRate_ = 220;

        std::weak_ptr<NanamiEngine::Module::NanamiUi::Button> button_;
        float appearRate_ = 0.0f;
        // NOTE: 0 で普段の札、1 で選ばれた札。選び直すと今の濃さから折り返す
        LibCore::Tween::TweenPlayer<float> highlightTween_;
        bool isHighlighted_ = false;
        float emberPhase_ = 0.0f;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(plate_));
            archive(CEREAL_NVP(plateLit_));
            archive(CEREAL_NVP(ember_));
            archive(CEREAL_NVP(label_));
            archive(CEREAL_NVP(labelShadow_));
            archive(CEREAL_NVP(labelColor_));
            archive(CEREAL_NVP(labelLitColor_));
            archive(CEREAL_NVP(highlightFadeSecs_));
            archive(CEREAL_NVP(emberPulseHz_));
            archive(CEREAL_NVP(emberMinBlendRate_));
            archive(CEREAL_NVP(emberMaxBlendRate_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(plate_));
            if (version >= 0) archive(CEREAL_NVP(plateLit_));
            if (version >= 0) archive(CEREAL_NVP(ember_));
            if (version >= 0) archive(CEREAL_NVP(label_));
            if (version >= 0) archive(CEREAL_NVP(labelShadow_));
            if (version >= 0) archive(CEREAL_NVP(labelColor_));
            if (version >= 0) archive(CEREAL_NVP(labelLitColor_));
            if (version >= 0) archive(CEREAL_NVP(highlightFadeSecs_));
            if (version >= 0) archive(CEREAL_NVP(emberPulseHz_));
            if (version >= 0) archive(CEREAL_NVP(emberMinBlendRate_));
            if (version >= 0) archive(CEREAL_NVP(emberMaxBlendRate_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::GameOverButton, 0);
