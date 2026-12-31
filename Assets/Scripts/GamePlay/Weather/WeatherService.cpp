#include "WeatherService.h"

#include <algorithm>
#include <cmath>
#include <Engine/Core/Platform/Render/Environment.h>
#include "Scripts/GamePlay/Sound/SoundPlayer.h"
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Core/Application/Configuration/ApplicationConfiguration.h>
#include <Engine/LibCore/Tween/Ease/Ease.h>
#include <Packages/Cinemachine/VirtualCamera/Behaviour/Shake/ShakeCameraBehaviour.h>
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Weather
{
    namespace
    {
        float Lerp(const float a, const float b, const float t) { return a + (b - a) * t; }
        glm::vec3 Lerp(const glm::vec3& a, const glm::vec3& b, const float t) { return a + (b - a) * t; }
    }

    WeatherService* WeatherService::instance_ = nullptr;

    void WeatherService::SetStorm(const float targetIntensity, const float blendSeconds)
    {
        const float target = std::clamp(targetIntensity, 0.0f, 1.0f);
        // NOTE: 同じ目標の指定は無視し、毎フレーム呼ばれても進行を二重に進めない
        if (target == stormTarget_)
            return;

        stormTarget_ = target;
        if (blendSeconds <= 0.0f)
        {
            stormIntensity_ = target;
            stormTween_.Stop();
            return;
        }
        stormTween_.Play(tweeny::from(stormIntensity_).to(target)
            .during(LibCore::Tween::Ms(blendSeconds))
            .via(LibCore::Tween::Ease(LibCore::EaseType::Linear)));
    }

    void WeatherService::Lightning(const float intensity, const float durationSeconds)
    {
        Flash(intensity, durationSeconds);
        pendingThunder_secs_ = thunderDelay_secs_;
    }

    void WeatherService::Flash(const float intensity, const float durationSeconds)
    {
        if (durationSeconds <= 0.0f)
            return;

        lightningStrength_ = std::clamp((std::max)(intensity, LightningBrightness()), 0.0f, 1.0f);
        lightningDuration_ = durationSeconds;
        lightningElapsed_  = 0.0f;
    }

    void WeatherService::OnAwake()
    {
        instance_ = this;

        using Config = NanamiEngine::Core::Application::Configuration::AppConfiguration;
        clearLightColor_ = glm::vec3(Config::GetLightDifR(), Config::GetLightDifG(), Config::GetLightDifB());

        distantThunderTimer_secs_ = distantThunderMaxInterval_secs_;
        if (flashRenderer_)
            flashRenderer_->SetBlendRate(0);
        if (clearFog_)
            clearFog_->SetDrivenExternally(true);

        SetStorm(initialStormIntensity_, 0.0f);
    }

    void WeatherService::OnUpdate()
    {
        if (!IsEnable())
            return;

        const float deltaTime = NanamiEngine::Time::DeltaTime();
        UpdateIntensity     (deltaTime);
        UpdateLightning     (deltaTime);
        UpdatePendingThunder(deltaTime);
        UpdateDistantThunder(deltaTime);

        ApplySky      ();
        ApplyFog      ();
        ApplyLight    ();
        ApplyShake    ();
        ApplyParticles();
    }

    void WeatherService::OnDestroy()
    {
        if (instance_ == this)
            instance_ = nullptr;

        RestoreClearWeather();
    }

    void WeatherService::UpdateIntensity(const float deltaTime)
    {
        if (!stormTween_.IsPlaying())
            return;

        // NOTE: ApplyFog が 0 と比較するので、終端は補間の丸めを避けて目標値ちょうどに揃える
        stormIntensity_ = stormTween_.Tick(deltaTime) ? stormTarget_ : stormTween_.Value();
    }

    void WeatherService::UpdateLightning(const float deltaTime)
    {
        if (lightningElapsed_ >= lightningDuration_)
            return;

        lightningElapsed_ += deltaTime;
    }

    void WeatherService::UpdatePendingThunder(const float deltaTime)
    {
        if (pendingThunder_secs_ < 0.0f)
            return;

        pendingThunder_secs_ -= deltaTime;
        if (pendingThunder_secs_ > 0.0f)
            return;

        pendingThunder_secs_ = -1.0f;
        if (thunderNearSound_)
            Sound::SoundPlayer::PlaySe(*thunderNearSound_.get(), Sound::SoundPlayer::Position());
    }

    void WeatherService::UpdateDistantThunder(const float deltaTime)
    {
        if (stormIntensity_ < distantThunderThreshold_)
            return;

        distantThunderTimer_secs_ -= deltaTime;
        if (distantThunderTimer_secs_ > 0.0f)
            return;

        std::uniform_real_distribution interval(distantThunderMinInterval_secs_, distantThunderMaxInterval_secs_);
        distantThunderTimer_secs_ = interval(random_);

        Flash(distantFlashStrength_, distantFlashDuration_secs_);

        std::uniform_int_distribution<int> pick(0, 1);
        const auto& sound = pick(random_) == 0 ? thunderFarSound1_ : thunderFarSound2_;
        if (sound)
            Sound::SoundPlayer::PlaySe(*sound.get(), Sound::SoundPlayer::Position());
    }

    float WeatherService::LightningBrightness() const
    {
        if (lightningElapsed_ >= lightningDuration_)
            return 0.0f;

        const float first  = std::exp(-lightningElapsed_ / firstFlashDecay_secs_);
        const float second = secondFlashStrength_
            * std::exp(-(std::max)(lightningElapsed_ - secondFlashDelay_secs_, 0.0f) / secondFlashDecay_secs_);
        return std::clamp((std::max)(first, second) * lightningStrength_, 0.0f, 1.0f);
    }

    void WeatherService::ApplySky() const
    {
        const glm::vec3 tint   = Lerp(clearSkyTint_.ToVec3(), stormSkyTint_.ToVec3(), stormIntensity_);
        const glm::vec3 litSky = Lerp(tint, glm::vec3(1.0f), LightningBrightness() * skyFlashWeight_);
        if (skyDomeUpper_) skyDomeUpper_->SetTint(litSky);
        if (skyDomeLower_) skyDomeLower_->SetTint(litSky);

        if (upperRotator_)
            upperRotator_->SetRotateSpeedDegPerSec(
                Lerp(clearUpperRotateSpeedDeg_, stormUpperRotateSpeedDeg_, stormIntensity_));
        if (lowerRotator_)
            lowerRotator_->SetRotateSpeedDegPerSec(
                Lerp(clearLowerRotateSpeedDeg_, stormLowerRotateSpeedDeg_, stormIntensity_));
        if (wallRotator_)
            wallRotator_->SetRotateSpeedDegPerSec(
                Lerp(clearWallRotateSpeedDeg_, stormWallRotateSpeedDeg_, stormIntensity_));
    }

    void WeatherService::ApplyFog() const
    {
        const std::shared_ptr<SceneFog> clearFog = clearFog_.get();
        if (stormIntensity_ <= 0.0f && !clearFog)
        {
            NanamiEngine::Platform::Render::Environment::SetFogEnabled(false);
            return;
        }

        const NanamiEngine::Color32 color = clearFog
            ? NanamiEngine::Color32::FromVec3(Lerp(clearFog->FogColor().ToVec3(), stormFogColor_.ToVec3(), stormIntensity_))
            : stormFogColor_;
        const float clearStart = clearFog ? clearFog->FogStart() : clearFogStart_;
        const float clearEnd   = clearFog ? clearFog->FogEnd()   : clearFogEnd_;

        NanamiEngine::Platform::Render::Environment::SetFogEnabled(true);
        NanamiEngine::Platform::Render::Environment::SetFogColor(color);
        NanamiEngine::Platform::Render::Environment::SetFogStartEnd(
            Lerp(clearStart, stormFogStart_, stormIntensity_),
            Lerp(clearEnd,   stormFogEnd_,   stormIntensity_));
    }

    void WeatherService::ApplyLight() const
    {
        const glm::vec3 base = Lerp(clearLightColor_, stormLightColor_.ToVec3(), stormIntensity_);
        const glm::vec3 lit  = Lerp(base, clearLightColor_ * lightningLightBoost_, LightningBrightness());
        NanamiEngine::Platform::Render::Environment::SetLightDiffuseColor(lit);

        if (flashRenderer_)
            flashRenderer_->SetBlendRate(static_cast<int>(LightningBrightness() * flashMaxBlendRate_));
    }

    void WeatherService::ApplyShake() const
    {
        if (stormIntensity_ <= 0.0f || maxSustainShake_ <= 0.0f)
            return;

        NanamiEngine::CineMachine::Behaviour::ShakeCameraBehaviour::SustainShakeMainCamera(stormIntensity_ * maxSustainShake_);
    }

    void WeatherService::ApplyParticles()
    {
        const bool shouldPlay = stormIntensity_ >= particlePlayThreshold_;
        if (shouldPlay == particlesPlaying_)
            return;

        particlesPlaying_ = shouldPlay;
        if (!gustParticle_)
            return;

        if (shouldPlay) gustParticle_->Play();
        else            gustParticle_->Stop();
    }

    void WeatherService::RestoreClearWeather() const
    {
        NanamiEngine::Platform::Render::Environment::SetFogEnabled(false);
        NanamiEngine::Platform::Render::Environment::SetLightDiffuseColor(clearLightColor_);
        if (skyDomeUpper_) skyDomeUpper_->SetTint(clearSkyTint_.ToVec3());
        if (skyDomeLower_) skyDomeLower_->SetTint(clearSkyTint_.ToVec3());
        if (flashRenderer_) flashRenderer_->SetBlendRate(0);
    }

    void WeatherService::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("skyDomeUpper_",     skyDomeUpper_    );
        LibCore::ImGuiHelper::OnDrawInputField("skyDomeLower_",     skyDomeLower_    );
        LibCore::ImGuiHelper::OnDrawInputField("upperRotator_",     upperRotator_    );
        LibCore::ImGuiHelper::OnDrawInputField("lowerRotator_",     lowerRotator_    );
        LibCore::ImGuiHelper::OnDrawInputField("flashRenderer_",    flashRenderer_   );
        LibCore::ImGuiHelper::OnDrawInputField("gustParticle_",     gustParticle_    );
        LibCore::ImGuiHelper::OnDrawInputField("thunderNearSound_", thunderNearSound_);
        LibCore::ImGuiHelper::OnDrawInputField("thunderFarSound1_", thunderFarSound1_);
        LibCore::ImGuiHelper::OnDrawInputField("thunderFarSound2_", thunderFarSound2_);
        LibCore::ImGuiHelper::OnDrawInputField("wallRotator_",      wallRotator_     );
        LibCore::ImGuiHelper::OnDrawInputField("clearFog_",         clearFog_        );
        clearSkyTint_   .DrawColorEdit("clearSkyTint_");
        stormSkyTint_   .DrawColorEdit("stormSkyTint_");
        LibCore::ImGuiHelper::OnDrawInputField("clearUpperRotateSpeedDeg_", clearUpperRotateSpeedDeg_);
        LibCore::ImGuiHelper::OnDrawInputField("stormUpperRotateSpeedDeg_", stormUpperRotateSpeedDeg_);
        LibCore::ImGuiHelper::OnDrawInputField("clearLowerRotateSpeedDeg_", clearLowerRotateSpeedDeg_);
        LibCore::ImGuiHelper::OnDrawInputField("stormLowerRotateSpeedDeg_", stormLowerRotateSpeedDeg_);
        stormFogColor_  .DrawColorEdit("stormFogColor_");
        LibCore::ImGuiHelper::OnDrawInputField("clearFogStart_",    clearFogStart_   );
        LibCore::ImGuiHelper::OnDrawInputField("clearFogEnd_",      clearFogEnd_     );
        LibCore::ImGuiHelper::OnDrawInputField("stormFogStart_",    stormFogStart_   );
        LibCore::ImGuiHelper::OnDrawInputField("stormFogEnd_",      stormFogEnd_     );
        stormLightColor_.DrawColorEdit("stormLightColor_");
        LibCore::ImGuiHelper::OnDrawInputField("maxSustainShake_",  maxSustainShake_ );
        LibCore::ImGuiHelper::OnDrawInputField("particlePlayThreshold_", particlePlayThreshold_);
        LibCore::ImGuiHelper::OnDrawInputField("flashMaxBlendRate_",     flashMaxBlendRate_    );
        LibCore::ImGuiHelper::OnDrawInputField("lightningLightBoost_",   lightningLightBoost_  );
        LibCore::ImGuiHelper::OnDrawInputField("thunderDelay_secs_",     thunderDelay_secs_    );
        LibCore::ImGuiHelper::OnDrawInputField("firstFlashDecay_secs_",  firstFlashDecay_secs_ );
        LibCore::ImGuiHelper::OnDrawInputField("secondFlashDelay_secs_", secondFlashDelay_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("secondFlashDecay_secs_", secondFlashDecay_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("secondFlashStrength_",   secondFlashStrength_  );
        LibCore::ImGuiHelper::OnDrawInputField("skyFlashWeight_",        skyFlashWeight_       );
        LibCore::ImGuiHelper::OnDrawInputField("distantFlashStrength_",      distantFlashStrength_     );
        LibCore::ImGuiHelper::OnDrawInputField("distantFlashDuration_secs_", distantFlashDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("distantThunderThreshold_",        distantThunderThreshold_);
        LibCore::ImGuiHelper::OnDrawInputField("distantThunderMinInterval_secs_", distantThunderMinInterval_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("distantThunderMaxInterval_secs_", distantThunderMaxInterval_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("initialStormIntensity_",   initialStormIntensity_  );
        LibCore::ImGuiHelper::OnDrawInputField("clearWallRotateSpeedDeg_", clearWallRotateSpeedDeg_);
        LibCore::ImGuiHelper::OnDrawInputField("stormWallRotateSpeedDeg_", stormWallRotateSpeedDeg_);

        ImGui::Separator();
        ImGui::Text("stormIntensity_: %.3f -> %.3f", stormIntensity_, stormTarget_);
        if (ImGui::Button("Storm 1.0")) SetStorm(1.0f, 3.0f);
        ImGui::SameLine();
        if (ImGui::Button("Clear"))     SetStorm(0.0f, 3.0f);
        ImGui::SameLine();
        if (ImGui::Button("Lightning")) Lightning(1.0f, 0.45f);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Weather::WeatherService);
#pragma endregion
