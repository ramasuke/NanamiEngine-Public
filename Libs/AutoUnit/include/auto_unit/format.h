// SPDX-License-Identifier: MIT
#ifndef AUTO_UNIT_FORMAT_H_
#define AUTO_UNIT_FORMAT_H_

// Format を付けた型を std::format で書けるようにする。
// <format> は重いので、marker.h とは分けてある。

#include <format>

#include "auto_unit/marker.h"

// 中の値と同じ書式 ({:>5}・{:.2f} など) をそのまま受ける。
template <::auto_unit::internal::UnitWith<::auto_unit::Option::Format> T,
          class CharT>
struct std::formatter<T, CharT> : std::formatter<typename T::value_type, CharT>
{
	template <class FormatContext>
	auto format(const T& unit, FormatContext& context) const
	{
		return std::formatter<typename T::value_type, CharT>::format(
		    unit.AsPrimitive(), context);
	}
};

#endif  // AUTO_UNIT_FORMAT_H_
