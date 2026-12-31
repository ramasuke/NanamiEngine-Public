#pragma once
#include <auto_unit/marker.h>

namespace GameCore::Damage
{
    // NOTE: ダメージ量。体力そのものである Health とは混ぜない
    struct DamageAmount final
    {
        AUTO_UNIT_OF(DamageAmount, int, Additive | Comparable)

        void OnDrawGui();

#pragma region Serialization Function
        // NOTE: 元が int だった既存データをそのまま読めるように、素の int として保存する
        template<class Archive>
        int save_minimal(const Archive&) const { return value_; }

        template<class Archive>
        void load_minimal(const Archive&, const int& value) { value_ = value; }
#pragma endregion
    };
}
