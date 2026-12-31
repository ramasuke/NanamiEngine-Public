#pragma once
#include <cstdint>
#include <string>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>

namespace GameCore::StatusParameter
{
    // NOTE: 値オブジェクト
    struct MoveSpeed final
    {
        AUTO_UNIT_OF(MoveSpeed, float, Additive | Scalable | Comparable)

        glm::vec2 operator*(const glm::vec2& vec) const { return vec * value_; }
        glm::vec3 operator*(const glm::vec3& vec) const { return vec * value_; }
        [[nodiscard]] std::string ToString() const { return std::to_string(value_); }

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
CEREAL_CLASS_VERSION(GameCore::StatusParameter::MoveSpeed, 0)
#pragma endregion
