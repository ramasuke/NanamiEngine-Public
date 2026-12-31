#pragma once
#include <assert.h>
#include <cstdint>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>

namespace GameCore::PlayerAvatar
{
    struct EnhancePower final
    {
        AUTO_UNIT_OF(EnhancePower, int, Additive | Comparable)

        // NOTE: 整数の割り算ではなく、割合を返す
        friend float operator/(const EnhancePower& lhs, const EnhancePower& rhs)
        {
            assert(rhs.value_ != 0 && "EnahancePower division by zero");
            return static_cast<float>(lhs.value_) / static_cast<float>(rhs.value_);
        }

        void OnDrawGui();

#pragma region Serialization Function
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(value_);
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(value_);
        }
#pragma endregion
    };

    inline EnhancePower operator*(const EnhancePower& lhs, const int rhs)
    {
        return EnhancePower(lhs.AsPrimitive() * rhs);
    }

    inline EnhancePower operator*(const int lhs, const EnhancePower& rhs)
    {
        return EnhancePower(lhs * rhs.AsPrimitive());
    }
}

CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::EnhancePower, 0)
