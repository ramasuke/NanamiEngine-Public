#pragma once
#include <cstdint>

#include "cereal/cereal.hpp"

namespace GameCore::PlayerAvatar
{
    // NOTE: 攻撃1段分の手応えパラメータ。踏み込みとヒットした瞬間の演出
    struct HitFeelParam final
    {
        explicit HitFeelParam(
            float shakeIntensity = 0.0f,
            float shakeDuration_secs = 0.0f,
            float particleScale = 0.0f,
            float targetShakeAmplitude = 0.0f,
            float targetShakeDuration_secs = 0.0f,
            float lungeSpeed = 0.0f);

        // NOTE: カメラシェイクの強度
        [[nodiscard]] float ShakeIntensity      () const { return shakeIntensity_;       }
        // NOTE: カメラシェイクの長さ[秒]
        [[nodiscard]] float ShakeDuration_secs  () const { return shakeDuration_secs_;   }
        // NOTE: 1.0 を等倍としたヒットパーティクルの拡大率
        [[nodiscard]] float ParticleScale       () const { return particleScale_;        }
        // NOTE: 被弾した相手モデルの揺れ幅[ワールド単位]。攻撃した本人の画面だけで揺らすローカル演出
        [[nodiscard]] float TargetShakeAmplitude    () const { return targetShakeAmplitude_;     }
        // NOTE: 被弾した相手モデルの揺れの長さ[秒]
        [[nodiscard]] float TargetShakeDuration_secs() const { return targetShakeDuration_secs_; }
        // NOTE: 発生までの前方への踏み込み速度。0なら踏み込まない
        [[nodiscard]] float LungeSpeed              () const { return lungeSpeed_;               }

    private:
        [[serialize(0)]] float shakeIntensity_;
        [[serialize(0)]] float shakeDuration_secs_;
        [[serialize(0)]] float particleScale_;
        [[serialize(1)]] float targetShakeAmplitude_;
        [[serialize(1)]] float targetShakeDuration_secs_;
        [[serialize(3)]] float lungeSpeed_;

#pragma region Serialization Function
    public:
        void OnDrawGui();
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(shakeIntensity_);
            archive(shakeDuration_secs_);
            archive(particleScale_);
            archive(targetShakeAmplitude_);
            archive(targetShakeDuration_secs_);
            archive(lungeSpeed_);
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            if (version < 2)
            {
                float legacyHitStopDuration_secs = 0.0f;
                float legacyHitStopTimeScale = 0.0f;
                archive(legacyHitStopDuration_secs);
                archive(legacyHitStopTimeScale);
            }
            archive(shakeIntensity_);
            archive(shakeDuration_secs_);
            archive(particleScale_);
            if (version >= 1) archive(targetShakeAmplitude_);
            if (version >= 1) archive(targetShakeDuration_secs_);
            if (version >= 3) archive(lungeSpeed_);
        }
#pragma endregion
    };

    inline HitFeelParam::HitFeelParam(
        const float shakeIntensity,
        const float shakeDuration_secs,
        const float particleScale,
        const float targetShakeAmplitude,
        const float targetShakeDuration_secs,
        const float lungeSpeed)
            : shakeIntensity_(shakeIntensity)
            , shakeDuration_secs_(shakeDuration_secs)
            , particleScale_(particleScale)
            , targetShakeAmplitude_(targetShakeAmplitude)
            , targetShakeDuration_secs_(targetShakeDuration_secs)
            , lungeSpeed_(lungeSpeed)
    {
    }
}

CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::HitFeelParam, 3)
