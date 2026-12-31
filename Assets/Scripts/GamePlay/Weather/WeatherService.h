#pragma once
#include <random>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Component/Skydome3D/SkyDome3D.h>
#include <Engine/Module/Component/Rotator/Rotator.h>
#include <Engine/Module/Component/ParticleRenderer/ParticleSystem.h>
#include <Engine/Module/Component/BlendImageRenderer/BlendImageRenderer.h>
#include <Engine/Module/Asset/Sound/SoundFile.h>
#include <Engine/Module/Color/Color32.h>
#include <Engine/LibCore/Tween/Player/TweenPlayer.h>
#include "SceneFog.h"

namespace GamePlay::Weather
{
    class WeatherService final : public NanamiEngine::Module::Component::ComponentBase,
                                 public NanamiEngine::Module::LifeCycleCallback::IAwakable,
                                 public NanamiEngine::Module::LifeCycleCallback::IUpdatable
    {
    public:
        static WeatherService* Instance() { return instance_; }

        // NOTE: 嵐の強さを blendSeconds かけて targetIntensity(0..1) へ寄せる
        void SetStorm(float targetIntensity, float blendSeconds);
        // NOTE: 落雷。閃光と、thunderDelay_secs_ 後の雷鳴
        void Lightning(float intensity, float durationSeconds);
        [[nodiscard]] float GetStormIntensity() const { return stormIntensity_; }
        // NOTE: 既にその強さを目標にしているか。毎フレーム同じ指示を送らないための判定
        [[nodiscard]] bool HasStormTarget(const float targetIntensity) const
        {
            return std::clamp(targetIntensity, 0.0f, 1.0f) == stormTarget_;
        }

    private:
        void OnAwake  () override;
        void OnUpdate () override;
        void OnDestroy() override;

        void Flash(float intensity, float durationSeconds);
        void UpdateIntensity     (float deltaTime);
        void UpdateLightning     (float deltaTime);
        void UpdatePendingThunder(float deltaTime);
        void UpdateDistantThunder(float deltaTime);
        void ApplySky      () const;
        void ApplyFog      () const;
        void ApplyLight    () const;
        void ApplyShake    () const;
        void ApplyParticles();
        void RestoreClearWeather() const;
        [[nodiscard]] float LightningBrightness() const;

        static WeatherService* instance_;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::SkyDome3D)         skyDomeUpper_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::SkyDome3D)         skyDomeLower_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::Rotator)           upperRotator_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::Rotator)           lowerRotator_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::BlendImageRenderer) flashRenderer_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ParticleSystem)    gustParticle_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile)             thunderNearSound_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile)             thunderFarSound1_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::SoundFile)             thunderFarSound2_;
        // NOTE: 巣の嵐の壁など、シーン固有の雲。空のドームと同じく嵐の強さで回転を速める
        [[serialize(0)]] FIELD(NanamiEngine::Module::Component::Rotator)           wallRotator_;
        // NOTE: 晴れのフォグ。あれば晴れの間もフォグを掛け、嵐へはこの値から補間する
        [[serialize(0)]] FIELD(SceneFog)                     clearFog_;

        [[serialize(0)]] NanamiEngine::Color32 clearSkyTint_ = NanamiEngine::Color32(255, 255, 255);
        [[serialize(0)]] NanamiEngine::Color32 stormSkyTint_ = NanamiEngine::Color32( 66,  74,  92);
        [[serialize(0)]] float clearUpperRotateSpeedDeg_ =   0.35f;
        [[serialize(0)]] float stormUpperRotateSpeedDeg_ =   8.00f;
        [[serialize(0)]] float clearLowerRotateSpeedDeg_ =  -0.60f;
        [[serialize(0)]] float stormLowerRotateSpeedDeg_ = -14.00f;
        [[serialize(0)]] NanamiEngine::Color32 stormFogColor_ = NanamiEngine::Color32(69, 74, 84);
        [[serialize(0)]] float clearFogStart_ = 1200.0f;
        [[serialize(0)]] float clearFogEnd_   = 5000.0f;
        [[serialize(0)]] float stormFogStart_ =  150.0f;
        [[serialize(0)]] float stormFogEnd_   =  900.0f;
        [[serialize(0)]] NanamiEngine::Color32 stormLightColor_ = NanamiEngine::Color32(115, 122, 148);
        [[serialize(0)]] float maxSustainShake_       = 0.06f;
        [[serialize(0)]] float particlePlayThreshold_ = 0.25f;
        [[serialize(0)]] int   flashMaxBlendRate_     = 235;
        [[serialize(0)]] float lightningLightBoost_   = 1.6f;
        [[serialize(0)]] float thunderDelay_secs_     = 0.25f;
        // NOTE: 1発目の鋭いピークが減衰しきる前に2発目を重ねると「近い雷」に見える
        [[serialize(0)]] float firstFlashDecay_secs_  = 0.05f;
        [[serialize(0)]] float secondFlashDelay_secs_ = 0.11f;
        [[serialize(0)]] float secondFlashDecay_secs_ = 0.09f;
        [[serialize(0)]] float secondFlashStrength_   = 0.65f;
        // NOTE: 落雷で空そのものが白く抜ける量。1.0にすると白飛びしすぎる
        [[serialize(0)]] float skyFlashWeight_ = 0.7f;
        [[serialize(0)]] float distantFlashStrength_      = 0.28f;
        [[serialize(0)]] float distantFlashDuration_secs_ = 0.5f;
        [[serialize(0)]] float distantThunderThreshold_        = 0.5f;
        [[serialize(0)]] float distantThunderMinInterval_secs_ = 6.0f;
        [[serialize(0)]] float distantThunderMaxInterval_secs_ = 10.0f;
        // NOTE: シーンを開いた時点の 0〜1 の嵐の強さ。0 なら晴れで始まる
        [[serialize(0)]] float initialStormIntensity_   = 0.0f;
        [[serialize(0)]] float clearWallRotateSpeedDeg_ = 1.5f;
        [[serialize(0)]] float stormWallRotateSpeedDeg_ = 6.0f;

        float stormIntensity_   = 0.0f;
        float stormTarget_      = 0.0f;
        LibCore::Tween::TweenPlayer<float> stormTween_;
        float lightningStrength_ = 0.0f;
        float lightningElapsed_  = 0.0f;
        float lightningDuration_ = 0.0f;
        float pendingThunder_secs_ = -1.0f;
        float distantThunderTimer_secs_ = 0.0f;
        bool  particlesPlaying_ = false;
        // NOTE: 起動時に Config から入ったライト色。ここへ戻すのが「晴れ」
        glm::vec3 clearLightColor_ = glm::vec3(1.0f, 1.0f, 1.0f);
        std::mt19937 random_{std::random_device{}()};

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(skyDomeUpper_));
            archive(CEREAL_NVP(skyDomeLower_));
            archive(CEREAL_NVP(upperRotator_));
            archive(CEREAL_NVP(lowerRotator_));
            archive(CEREAL_NVP(flashRenderer_));
            archive(CEREAL_NVP(gustParticle_));
            archive(CEREAL_NVP(thunderNearSound_));
            archive(CEREAL_NVP(thunderFarSound1_));
            archive(CEREAL_NVP(thunderFarSound2_));
            archive(CEREAL_NVP(clearSkyTint_));
            archive(CEREAL_NVP(stormSkyTint_));
            archive(CEREAL_NVP(clearUpperRotateSpeedDeg_));
            archive(CEREAL_NVP(stormUpperRotateSpeedDeg_));
            archive(CEREAL_NVP(clearLowerRotateSpeedDeg_));
            archive(CEREAL_NVP(stormLowerRotateSpeedDeg_));
            archive(CEREAL_NVP(stormFogColor_));
            archive(CEREAL_NVP(clearFogStart_));
            archive(CEREAL_NVP(clearFogEnd_));
            archive(CEREAL_NVP(stormFogStart_));
            archive(CEREAL_NVP(stormFogEnd_));
            archive(CEREAL_NVP(stormLightColor_));
            archive(CEREAL_NVP(maxSustainShake_));
            archive(CEREAL_NVP(particlePlayThreshold_));
            archive(CEREAL_NVP(flashMaxBlendRate_));
            archive(CEREAL_NVP(lightningLightBoost_));
            archive(CEREAL_NVP(thunderDelay_secs_));
            archive(CEREAL_NVP(firstFlashDecay_secs_));
            archive(CEREAL_NVP(secondFlashDelay_secs_));
            archive(CEREAL_NVP(secondFlashDecay_secs_));
            archive(CEREAL_NVP(secondFlashStrength_));
            archive(CEREAL_NVP(skyFlashWeight_));
            archive(CEREAL_NVP(distantFlashStrength_));
            archive(CEREAL_NVP(distantFlashDuration_secs_));
            archive(CEREAL_NVP(distantThunderThreshold_));
            archive(CEREAL_NVP(distantThunderMinInterval_secs_));
            archive(CEREAL_NVP(distantThunderMaxInterval_secs_));
            archive(CEREAL_NVP(wallRotator_));
            archive(CEREAL_NVP(initialStormIntensity_));
            archive(CEREAL_NVP(clearWallRotateSpeedDeg_));
            archive(CEREAL_NVP(stormWallRotateSpeedDeg_));
            archive(CEREAL_NVP(clearFog_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(skyDomeUpper_));
            if (version >= 0) archive(CEREAL_NVP(skyDomeLower_));
            if (version >= 0) archive(CEREAL_NVP(upperRotator_));
            if (version >= 0) archive(CEREAL_NVP(lowerRotator_));
            if (version >= 0) archive(CEREAL_NVP(flashRenderer_));
            [[serialize(0)]] FIELD(NanamiEngine::Module::Component::ParticleSystem) wispParticle_;
            if (version <= 0) archive(CEREAL_NVP(wispParticle_));
            if (version >= 0) archive(CEREAL_NVP(gustParticle_));
            if (version >= 0) archive(CEREAL_NVP(thunderNearSound_));
            if (version >= 0) archive(CEREAL_NVP(thunderFarSound1_));
            if (version >= 0) archive(CEREAL_NVP(thunderFarSound2_));
            LoadColor(archive, version, "clearSkyTint_", clearSkyTint_);
            LoadColor(archive, version, "stormSkyTint_", stormSkyTint_);
            if (version >= 0) archive(CEREAL_NVP(clearUpperRotateSpeedDeg_));
            if (version >= 0) archive(CEREAL_NVP(stormUpperRotateSpeedDeg_));
            if (version >= 0) archive(CEREAL_NVP(clearLowerRotateSpeedDeg_));
            if (version >= 0) archive(CEREAL_NVP(stormLowerRotateSpeedDeg_));
            LoadColor(archive, version, "stormFogColor_", stormFogColor_);
            if (version >= 0) archive(CEREAL_NVP(clearFogStart_));
            if (version >= 0) archive(CEREAL_NVP(clearFogEnd_));
            if (version >= 0) archive(CEREAL_NVP(stormFogStart_));
            if (version >= 0) archive(CEREAL_NVP(stormFogEnd_));
            LoadColor(archive, version, "stormLightColor_", stormLightColor_);
            if (version >= 0) archive(CEREAL_NVP(maxSustainShake_));
            if (version >= 0) archive(CEREAL_NVP(particlePlayThreshold_));
            if (version >= 0) archive(CEREAL_NVP(flashMaxBlendRate_));
            if (version >= 0) archive(CEREAL_NVP(lightningLightBoost_));
            if (version >= 0) archive(CEREAL_NVP(thunderDelay_secs_));
            if (version >= 0) archive(CEREAL_NVP(firstFlashDecay_secs_));
            if (version >= 0) archive(CEREAL_NVP(secondFlashDelay_secs_));
            if (version >= 0) archive(CEREAL_NVP(secondFlashDecay_secs_));
            if (version >= 0) archive(CEREAL_NVP(secondFlashStrength_));
            if (version >= 0) archive(CEREAL_NVP(skyFlashWeight_));
            if (version >= 0) archive(CEREAL_NVP(distantFlashStrength_));
            if (version >= 0) archive(CEREAL_NVP(distantFlashDuration_secs_));
            if (version >= 0) archive(CEREAL_NVP(distantThunderThreshold_));
            if (version >= 0) archive(CEREAL_NVP(distantThunderMinInterval_secs_));
            if (version >= 0) archive(CEREAL_NVP(distantThunderMaxInterval_secs_));
            if (version >= 3) archive(CEREAL_NVP(wallRotator_));
            if (version >= 3) archive(CEREAL_NVP(initialStormIntensity_));
            if (version >= 3) archive(CEREAL_NVP(clearWallRotateSpeedDeg_));
            if (version >= 3) archive(CEREAL_NVP(stormWallRotateSpeedDeg_));
            if (version >= 4) archive(CEREAL_NVP(clearFog_));
        }

    private:
        // NOTE: 旧版は色を 0..1 の glm::vec3 で保存していたので読み替える
        template<class Archive>
        static void LoadColor(Archive& archive, const std::uint32_t version, const char* name, NanamiEngine::Color32& color)
        {
            if (version >= 2)
            {
                archive(cereal::make_nvp(name, color));
                return;
            }
            glm::vec3 legacy;
            archive(cereal::make_nvp(name, legacy));
            color = NanamiEngine::Color32::FromVec3(legacy);
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Weather::WeatherService, 4);
