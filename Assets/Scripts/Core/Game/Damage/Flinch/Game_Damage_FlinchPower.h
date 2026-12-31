#pragma once
#include <string>

#include <auto_unit/marker.h>

namespace GameCore::Damage
{
    // NOTE: 攻撃の怯み値
    struct FlinchPower final
    {
        AUTO_UNIT_OF(FlinchPower, int, Comparable)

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
