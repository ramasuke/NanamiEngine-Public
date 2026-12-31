#pragma once
#include <cstdint>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>

namespace GameCore::StatusParameter
{
    // NOTE: 値オブジェクト
    struct Health final
    {
        AUTO_UNIT_OF(Health, int, Comparable)

        void OnDrawGui();

        // NOTE: 整数の割り算ではなく、割合を返す
        float operator/(const Health& rhs) const;

#pragma region Serialization Function
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(CEREAL_NVP(value_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(CEREAL_NVP(value_));
        }
#pragma endregion
    };
}
