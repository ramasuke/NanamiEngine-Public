#pragma once
#include <cstdint>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>
#include "Scripts/Core/Game/Damage/Amount/Game_Damage_DamageAmount.h"
#include "Scripts/Core/Game/Damage/Flinch/Game_Damage_FlinchPower.h"

namespace GameCore::Damage
{
    struct PhysicsPower final
    {
        struct Parts
        {
            [[serialize(0)]] Damage::DamageAmount value_;
            [[serialize(1)]] Damage::FlinchPower  flinchPower_;

            bool operator==(const Parts&) const = default;

            template<class Archive>
            void save(Archive& archive, const std::uint32_t version) const {
                archive(CEREAL_NVP(value_));
                archive(CEREAL_NVP(flinchPower_));
            }

            template<class Archive>
            void load(Archive& archive, const std::uint32_t version) {
                if (version >= 0) archive(CEREAL_NVP(value_));
                if (version >= 1) archive(CEREAL_NVP(flinchPower_));
            }
        };

        AUTO_UNIT_OF(PhysicsPower, Parts)

        explicit PhysicsPower(Damage::DamageAmount amount, Damage::FlinchPower flinchPower = Damage::FlinchPower());
        [[nodiscard]] DamageAmount Value() const { return value_.value_; }
        // NOTE: 敵の怯み耐性を超えると怯ませて、攻撃もキャンセルさせる
        [[nodiscard]] Damage::FlinchPower FlinchPower() const { return value_.flinchPower_; }
        // NOTE: 怯み値はそのままに威力だけを差し替える
        [[nodiscard]] PhysicsPower WithValue(const DamageAmount value) const { return PhysicsPower(value, value_.flinchPower_); }
        void OnDrawGui();

#pragma region Serialization Function
        // NOTE: 既存データと同じく、中の 2 つの値を直に並べて保存する
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const { value_.save(archive, version); }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) { value_.load(archive, version); }
#pragma endregion
    };
}
CEREAL_CLASS_VERSION(GameCore::Damage::PhysicsPower, 1)
