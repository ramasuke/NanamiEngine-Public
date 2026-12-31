#pragma once
#include <type_traits>

#include <cereal/cereal.hpp>

namespace GameCore::StatusParameter
{
    // NOTE: 値オブジェクトを中の値だけで読み書きする。素の int や float で保存した既存データをそのまま読める
    template<class T>
    class PrimitiveRef final
    {
    public:
        using Primitive = typename std::remove_const_t<T>::value_type;

        explicit PrimitiveRef(T& unit) : unit_(unit) {}

        template<class Archive>
        Primitive save_minimal(const Archive&) const { return unit_.AsPrimitive(); }

        template<class Archive>
        void load_minimal(const Archive&, const Primitive& value)
        {
            if constexpr (!std::is_const_v<T>)
                unit_ = T(value);
        }

    private:
        T& unit_;
    };
}

#define PRIMITIVE_NVP(member) ::cereal::make_nvp(#member, ::GameCore::StatusParameter::PrimitiveRef(member))
