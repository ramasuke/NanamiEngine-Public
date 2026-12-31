#pragma once
#include <string>

#include <auto_unit/marker.h>
#include "Game_Damage_FlinchPower.h"

namespace GameCore::Damage
{
    // NOTE: 敵の怯み耐性。負にすると怯み値 0 の攻撃でも怯むので、雑魚敵に使う
    struct FlinchResistance final
    {
        AUTO_UNIT_OF(FlinchResistance, int)

        [[nodiscard]] constexpr bool IsFlinchedBy(const FlinchPower power) const { return power.AsPrimitive() > value_; }
        void OnDrawInputField(const std::string& label);

#pragma region Serialization Function
        // NOTE: 元が int だった既存データをそのまま読めるように、素の int として保存する
        template<class Archive>
        int save_minimal(const Archive&) const { return value_; }

        template<class Archive>
        void load_minimal(const Archive&, const int& value) { value_ = value; }
#pragma endregion
    };
}
