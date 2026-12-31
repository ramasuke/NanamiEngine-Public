#include "Ui_LockOnReticle.h"

#include <algorithm>
#include <cmath>

#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Core/Platform/Draw2D/Draw2D.h>
#include <Engine/Core/Platform/Render/Camera.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/LibCore/Tween/Ease/Ease.h>
#include "Scripts/Core/Game/PlayerAvatar/CameraGroup/PlayerAvatarCameraGroupBase.h"
#include "Scripts/Core/Game/PlayerAvatar/LockOnTarget/ILockOnTarget.h"
#include "Scripts/GamePlay/Sound/UiSoundBank.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Ui
{
    namespace
    {
        constexpr float PI             = 3.14159265f;
        constexpr float MIN_SCALE_RATE = 0.001f;
    }

    void LockOnReticle::InitRenderer()
    {
        // NOTE: candidateFade_secs_ をロード後の値で使うため、コンストラクタではなくここで組む
        candidateFade_.Set(tweeny::from(0.0f).to(1.0f)
            .during(LibCore::Tween::Ms(candidateFade_secs_))
            .via(LibCore::Tween::Ease(LibCore::EaseType::OutQuad)));
    }

    std::shared_ptr<GameCore::PlayerAvatar::PlayerAvatarCameraGroupBase> LockOnReticle::CatchCameraGroup()
    {
        if (const auto cameraGroup = cameraGroup_.lock())
            return cameraGroup;

        const auto parent = Transform().GetParent();
        if (!parent)
            return nullptr;

        cameraGroup_ = parent->Components().Catch<GameCore::PlayerAvatar::PlayerAvatarCameraGroupBase>();
        return cameraGroup_.lock();
    }

    void LockOnReticle::OnUpdate()
    {
        const float deltaTime = NanamiEngine::Time::DeltaTime();
        elapsed_secs_ += deltaTime;
        ringAngle_    += ringRotateSpeed_ * deltaTime;

        const auto cameraGroup = CatchCameraGroup();
        const bool isLockedOn  = cameraGroup && cameraGroup->IsLockedOn();

        // NOTE: 対象が死亡して weak_ptr が切れた場合も、ロック解除と同じく解除演出にする
        // NOTE: 別の敵へ切り替えたら確定演出をやり直す
        const auto target     = isLockedOn ? cameraGroup->LockOnTarget().lock() : nullptr;
        const bool isEngaged  = target != nullptr;
        if (isEngaged && (!wasEngaged_ || target != lockedTarget_.lock()))
        {
            phase_        = Phase::Engaging;
            lockedTarget_ = target;
            PlayEngage();
            Sound::UiSoundBank::Play(uiSounds_, Sound::UiSe::HudLockOn);
        }
        else if (!isEngaged && wasEngaged_)
        {
            // NOTE: lockedTarget_ は残し、生きていれば解除演出中も対象に追従させる
            phase_ = Phase::Releasing;
            PlayRelease();
        }
        wasEngaged_ = isEngaged;

        const bool isPhaseFinished = scaleRateTween_.Tick(deltaTime);
        alphaTween_       .Tick(deltaTime);
        bracketAngleTween_.Tick(deltaTime);
        if (isPhaseFinished && phase_ == Phase::Engaging)
            phase_ = Phase::Locked;
        if (isPhaseFinished && phase_ == Phase::Releasing)
        {
            phase_ = Phase::Hidden;
            lockedTarget_.reset();
        }

        const auto candidate = cameraGroup && !isLockedOn ? cameraGroup->LockOnCandidate().lock() : nullptr;
        if (candidate)
            candidateTarget_ = candidate;

        // NOTE: 候補が消えた後も、最後の位置でフェードアウトさせる
        if (candidate)
            candidateFade_.PlayForward();
        else
            candidateFade_.PlayBackward();
        candidateFade_.Tick(deltaTime);
    }

    void LockOnReticle::PlayEngage()
    {
        const uint16_t duration = LibCore::Tween::Ms(engageDuration_secs_);
        scaleRateTween_.Play(tweeny::from(engageStartScaleRate_).to(1.0f)
            .during(duration).via(LibCore::Tween::Ease(LibCore::EaseType::OutBack)));
        alphaTween_.Play(tweeny::from(0.0f).to(1.0f)
            .during(duration).via(LibCore::Tween::Ease(LibCore::EaseType::OutQuad)));
        bracketAngleTween_.Play(tweeny::from(engageBracketAngle_rad_).to(0.0f)
            .during(duration).via(LibCore::Tween::Ease(LibCore::EaseType::OutBack)));
    }

    void LockOnReticle::PlayRelease()
    {
        const uint16_t duration = LibCore::Tween::Ms(releaseDuration_secs_);
        scaleRateTween_.Play(tweeny::from(1.0f).to(releaseEndScaleRate_)
            .during(duration).via(LibCore::Tween::Ease(LibCore::EaseType::OutQuad)));
        alphaTween_.Play(tweeny::from(1.0f).to(0.0f)
            .during(duration).via(LibCore::Tween::Ease(LibCore::EaseType::OutQuad)));
    }

    void LockOnReticle::OnUserInterfaceRender()
    {
        if (!IsEnable())
            return;

        // NOTE: Update 順による1フレーム遅れを避けるため、対象の位置は全ての Update が終わった描画時点で取る
        if (candidateFade_.Value() > 0.0f)
        {
            if (const auto candidate = candidateTarget_.lock())
                candidatePointWorld_ = GameCore::PlayerAvatar::ILockOnTarget::PositionOf(*candidate);

            const float pulse = 0.75f + 0.25f * std::sin(elapsed_secs_ * 2.0f * PI / (std::max)(candidatePulsePeriod_secs_, 0.001f));
            DrawSprite(
                candidateSprite_.get(),
                candidatePointWorld_,
                candidateScale_,
                0.0f,
                candidateFade_.Value() * candidateAlpha_ * pulse);
        }

        if (phase_ == Phase::Hidden)
            return;

        if (const auto target = lockedTarget_.lock())
            lockOnPointWorld_ = GameCore::PlayerAvatar::ILockOnTarget::PositionOf(*target);

        float scaleRate    = 1.0f;
        float alpha        = 1.0f;
        float bracketAngle = 0.0f;
        float breathRate   = 1.0f;
        switch (phase_)
        {
        case Phase::Engaging:
            scaleRate    = scaleRateTween_.Value();
            alpha        = alphaTween_.Value();
            bracketAngle = bracketAngleTween_.Value();
            break;
        case Phase::Locked:
            breathRate = 1.0f + lockedBreathScale_ * (0.5f - 0.5f * std::cos(elapsed_secs_ * 2.0f * PI / (std::max)(lockedBreathPeriod_secs_, 0.001f)));
            break;
        case Phase::Releasing:
            scaleRate = scaleRateTween_.Value();
            alpha     = alphaTween_.Value();
            break;
        case Phase::Hidden:
            return;
        }

        const float scale = reticleScale_ * std::max(scaleRate, MIN_SCALE_RATE);
        DrawSprite(ringSprite_   .get(), lockOnPointWorld_, scale,              ringAngle_,   alpha);
        DrawSprite(bracketSprite_.get(), lockOnPointWorld_, scale * breathRate, bracketAngle, alpha);
    }

    float LockOnReticle::DistanceScaleRate(const glm::vec3& worldPos) const
    {
        // NOTE: 1ユニットが何ピクセルに映るかを、referenceDistance_ 先での値との比にする
        const float maxRate = std::max(minDistanceScale_, maxDistanceScale_);
        const float tanHalfFov = std::tan(NanamiEngine::Platform::Render::Camera::Fov() * 0.5f);
        const int screenHeight = NanamiEngine::Platform::Draw2D::ScreenSize().y;
        if (referenceDistance_ <= 0.0f || tanHalfFov <= 0.0f || screenHeight <= 0)
            return maxRate;

        const glm::vec3 a    = NanamiEngine::Platform::Render::Camera::WorldToScreen(worldPos);
        const glm::vec3 b    = NanamiEngine::Platform::Render::Camera::WorldToScreen(worldPos + NanamiEngine::Platform::Render::Camera::UpVector());
        const float  current = std::hypot(b.x - a.x, b.y - a.y);
        const float  reference = static_cast<float>(screenHeight) * 0.5f / (tanHalfFov * referenceDistance_);

        return std::clamp(current / reference, minDistanceScale_, maxRate);
    }

    void LockOnReticle::DrawSprite(
        const std::shared_ptr<NanamiEngine::Module::Asset::SpriteFile>& sprite,
        const glm::vec3& worldPos,
        const float scale,
        const float angle,
        const float alpha) const
    {
        if (!sprite || alpha <= 0.0f || scale <= 0.0f)
            return;

        const glm::vec3 screenPos = NanamiEngine::Platform::Render::Camera::WorldToScreen(worldPos);
        // NOTE: z が 0..1 の外なら、背後などカメラの視界外
        if (screenPos.z < 0.0f || screenPos.z > 1.0f)
            return;

        NanamiEngine::Platform::Draw2D::SetBlendModeAlpha(LibCore::Dxlib::BlendMode::Alpha, alpha);
        NanamiEngine::Platform::Draw2D::DrawRotaGraph(glm::vec2(screenPos.x, screenPos.y), scale * DistanceScaleRate(worldPos), angle, sprite->GetDxLibHandle());
        NanamiEngine::Platform::Draw2D::SetBlendMode(LibCore::Dxlib::BlendMode::NoBlend, 255);
    }

    void LockOnReticle::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("renderOrder_",          renderOrder_);
        LibCore::ImGuiHelper::OnDrawInputField("ringSprite_",           ringSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("bracketSprite_",        bracketSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("candidateSprite_",      candidateSprite_);
        LibCore::ImGuiHelper::OnDrawInputField("reticleScale_",         reticleScale_);
        LibCore::ImGuiHelper::OnDrawInputField("candidateScale_",       candidateScale_);
        LibCore::ImGuiHelper::OnDrawInputField("candidateAlpha_",       candidateAlpha_);
        LibCore::ImGuiHelper::OnDrawInputField("ringRotateSpeed_",      ringRotateSpeed_);
        LibCore::ImGuiHelper::OnDrawInputField("lockedBreathScale_",    lockedBreathScale_);
        LibCore::ImGuiHelper::OnDrawInputField("engageDuration_secs_",  engageDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("engageStartScaleRate_", engageStartScaleRate_);
        LibCore::ImGuiHelper::OnDrawInputField("releaseDuration_secs_", releaseDuration_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("releaseEndScaleRate_",  releaseEndScaleRate_);
        LibCore::ImGuiHelper::OnDrawInputField("referenceDistance_",    referenceDistance_);
        LibCore::ImGuiHelper::OnDrawInputField("minDistanceScale_",     minDistanceScale_);
        LibCore::ImGuiHelper::OnDrawInputField("maxDistanceScale_",     maxDistanceScale_);
        LibCore::ImGuiHelper::OnDrawInputField("uiSounds_", uiSounds_);
        LibCore::ImGuiHelper::OnDrawInputField("candidateFade_secs_", candidateFade_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("candidatePulsePeriod_secs_", candidatePulsePeriod_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("lockedBreathPeriod_secs_", lockedBreathPeriod_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("engageBracketAngle_rad_", engageBracketAngle_rad_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Ui::LockOnReticle);
#pragma endregion
