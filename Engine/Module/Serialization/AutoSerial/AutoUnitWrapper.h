#pragma once
#include <utility>

#include <auto_serial/wrapper.h>
#include <auto_unit/marker.h>

// NOTE: AutoUnit の型を中の値として読み書きさせる。素の値で書いたデータとバイトも JSON も同じになる
template<auto_unit::Unit T>
struct auto_serial::Wrapper<T>
{
    using Inner = typename T::value_type;

    static const Inner& Get(const T& unit)
    {
        return unit.AsPrimitive();
    }

    static T From(Inner inner)
    {
        return T(std::move(inner));
    }
};
