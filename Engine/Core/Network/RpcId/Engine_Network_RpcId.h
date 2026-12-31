#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>
#include <string>
#include <type_traits>

#include <auto_unit/marker.h>
#include <cereal/cereal.hpp>

namespace NanamiEngine::Core::Network
{
    // NOTE: 汎用 RPC の識別子。使う側の enum の数値をそのまま保持する
    struct NANAMI_API RpcId final
    {
        AUTO_UNIT_OF(RpcId, uint32_t, Comparable)

        template<typename E>
        requires(std::is_enum_v<E> || std::is_integral_v<E>)
        static constexpr RpcId Create(const E value)
        {
            return RpcId(static_cast<uint32_t>(value));
        }

        template<typename Archive>
        void serialize(Archive& archive)
        {
            archive(value_);
        }

        [[nodiscard]] std::string ToString() const;
    };
}
