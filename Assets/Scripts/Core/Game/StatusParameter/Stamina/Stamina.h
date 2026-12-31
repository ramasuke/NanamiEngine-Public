#pragma once
#include <cstdint>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>

namespace GameCore::StatusParameter
{
    // NOTE: 値オブジェクト
    struct Stamina final
    {
        AUTO_UNIT_OF(Stamina, float, Additive | Comparable)

        float operator/(const Stamina& rhs) const;

        void OnDrawGui();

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

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GameCore::StatusParameter::Stamina, 0)
#pragma endregion
