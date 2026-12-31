#include "NoiseCameraBehaviour.h"

#include <algorithm>
#include <glm/gtc/noise.hpp>
#include "Engine/Core/Application/Time/Time.h"
#include "Engine/Module/GameObject/Transform/Transform.h"
#include "Packages/Cinemachine/Brain/CinemachineCameraBrain.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::CineMachine::Behaviour
{
    namespace
    {
        constexpr int   MAX_OCTAVES          = 8;
        constexpr float OCTAVE_SEED_STEP     = 17.31f;
        constexpr float ROTATION_SEED_OFFSET = 131.7f;
    }

    void NoiseCameraBehaviour::OnBecameLive()
    {
        // NOTE: カメラが切り替わった瞬間に揺れが急に乗らないよう、0 からフェードインさせる
        weight_ = 0.0f;
    }

    float NoiseCameraBehaviour::FractalNoise(const float seed, const float t) const
    {
        const int octaves = std::clamp(octaves_, 1, MAX_OCTAVES);

        float value        = 0.0f;
        float amplitude    = 1.0f;
        float frequency    = 1.0f;
        float amplitudeSum = 0.0f;
        for (int i = 0; i < octaves; ++i)
        {
            value        += glm::perlin(glm::vec2(seed + OCTAVE_SEED_STEP * static_cast<float>(i), t * frequency)) * amplitude;
            amplitudeSum += amplitude;
            amplitude    *= 0.5f;
            frequency    *= 2.0f;
        }
        return value / amplitudeSum;
    }

    void NoiseCameraBehaviour::MainCameraCallback()
    {
        const float dt = Time::DeltaTime();
        time_ += dt * frequencyGain_;

        if (blendIn_secs_ > 0.0f)
            weight_ = std::min(1.0f, weight_ + dt / blendIn_secs_);
        else
            weight_ = 1.0f;

        const float gain = amplitudeGain_ * glm::smoothstep(0.0f, 1.0f, weight_);
        if (gain <= 0.0f)
            return;

        const float t = time_ * frequency_;

        const glm::vec3 posNoise(
            FractalNoise(seed_.x, t),
            FractalNoise(seed_.y, t),
            FractalNoise(seed_.z, t));
        const glm::vec3 rotNoise(
            FractalNoise(seed_.x + ROTATION_SEED_OFFSET, t),
            FractalNoise(seed_.y + ROTATION_SEED_OFFSET, t),
            FractalNoise(seed_.z + ROTATION_SEED_OFFSET, t));

        const glm::vec3 posOffset = gain * positionAmplitude_ * posNoise;
        const glm::vec3 angleRad  = gain * glm::radians(rotationAmplitude_deg_) * rotNoise;

        auto* brain = CinemachineCameraBrain::Instance();
        if (!brain)
            return;

        const glm::vec3 brainPos = brain->Transform().GetWorldPos();
        const glm::quat brainRot = brain->Transform().GetWorldRot();

        brain->Transform().SetWorldPos(brainPos + brainRot * posOffset);
        brain->Transform().SetWorldRot(brainRot * glm::quat(angleRad));
    }

    void NoiseCameraBehaviour::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("rotationAmplitude_deg_", rotationAmplitude_deg_);
        LibCore::ImGuiHelper::OnDrawInputField("positionAmplitude_",     positionAmplitude_);
        LibCore::ImGuiHelper::OnDrawInputField("frequency_",             frequency_);
        LibCore::ImGuiHelper::OnDrawInputField("octaves_",               octaves_);
        LibCore::ImGuiHelper::OnDrawInputField("amplitudeGain_",         amplitudeGain_);
        LibCore::ImGuiHelper::OnDrawInputField("frequencyGain_",         frequencyGain_);
        LibCore::ImGuiHelper::OnDrawInputField("blendIn_secs_",          blendIn_secs_);
        LibCore::ImGuiHelper::OnDrawInputField("seed_",                  seed_);
    }
}

#pragma region SerializationMacro
// NOTE: 登録名は保存済みファイルに型名として残るので綴りを変えず、ここで名前を見えるようにする
namespace CineMachine = NanamiEngine::CineMachine;
ENGINE_REGISTER_COMPONENT(CineMachine::Behaviour::NoiseCameraBehaviour);
NANAMI_REGISTER_POLYMORPHIC_RELATION(CineMachine::IVirtualCameraBehaviour, NanamiEngine::CineMachine::Behaviour::NoiseCameraBehaviour);
#pragma endregion
