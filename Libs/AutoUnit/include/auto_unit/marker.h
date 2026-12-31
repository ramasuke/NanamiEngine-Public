// SPDX-License-Identifier: MIT
#ifndef AUTO_UNIT_MARKER_H_
#define AUTO_UNIT_MARKER_H_

#include <compare>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iosfwd>
#include <type_traits>
#include <utility>

namespace auto_unit
{

// 印に書く、出す機能 (UnitGenerator の UnitGenerateOptions にあたる)。|
// でつなぐ。 無ければ、値の出し入れと == だけ。
enum class Option : unsigned
{
	None = 0,
	Additive = 1u << 0,  // Unit ± Unit・+= -=・単項 + -
	Scalable =
	    1u << 1,  // Unit * 数・数 * Unit・Unit / 数・*= /=・Unit / Unit → 数
	Comparable = 1u << 2,     // < <= > >= <=>
	Incrementable = 1u << 3,  // ++ --
	Hash = 1u << 4,           // std::hash
	Format = 1u << 5,    // operator<<・std::formatter (auto_unit/format.h)
	Implicit = 1u << 6,  // 中の値の型からの暗黙の変換
};

constexpr Option operator|(Option a, Option b) noexcept
{
	return static_cast<Option>(static_cast<unsigned>(a) |
	                           static_cast<unsigned>(b));
}

// 印の付いた型。
template <class T>
concept Unit = requires {
	typename T::value_type;
	{
		T::kAutoUnitOptions
	} -> std::same_as<const Option&>;
};

namespace internal
{

// 印の引数 (0 個以上) を 1 つにまとめる。
template <class... Options>
constexpr Option Combine(Options... options) noexcept
{
	return (Option::None | ... | options);
}

constexpr bool HasOption(Option all, Option one) noexcept
{
	return (static_cast<unsigned>(all) & static_cast<unsigned>(one)) != 0;
}

// 印の付いた型で、その機能を出すもの。
template <class T, Option option>
concept UnitWith = Unit<T> && HasOption(T::kAutoUnitOptions, option);

// <=> があればそれを、無ければ < から順序を作る。
template <class Value>
constexpr auto Compare(const Value& a, const Value& b)
{
	if constexpr (std::three_way_comparable<Value>)
	{
		return a <=> b;
	}
	else
	{
		return a < b   ? std::weak_ordering::less
		       : b < a ? std::weak_ordering::greater
		               : std::weak_ordering::equivalent;
	}
}

// 印の使い方の間違いを、コンパイルで止める。
template <class T>
constexpr void Check() noexcept
{
	using Value = typename T::value_type;
	static_assert(sizeof(T) == sizeof(Value),
	              "AutoUnit: a unit holds exactly one value. Do not add data "
	              "members; wrap a type that "
	              "has them instead.");
	static_assert(
	    !HasOption(T::kAutoUnitOptions, Option::Additive) ||
	        requires(const Value& v) { v + v; },
	    "AutoUnit: Additive needs operator+ on the value type.");
	static_assert(
	    !HasOption(T::kAutoUnitOptions, Option::Comparable) ||
	        requires(const Value& v) {
		        {
			        v < v
		        } -> std::convertible_to<bool>;
	        },
	    "AutoUnit: Comparable needs operator< on the value type.");
	static_assert(
	    !HasOption(T::kAutoUnitOptions, Option::Incrementable) ||
	        requires(Value& v) { ++v; },
	    "AutoUnit: Incrementable needs operator++ on the value type.");
	static_assert(
	    !HasOption(T::kAutoUnitOptions, Option::Hash) ||
	        requires(const Value& v) { std::hash<Value>{}(v); },
	    "AutoUnit: Hash needs std::hash of the value type.");
}

}  // namespace internal
}  // namespace auto_unit

// その機能を出す型でだけ使える friend の頭。
// テンプレートでない friend には requires
// を付けられないので、テンプレートにする。
#define AUTO_UNIT_INTERNAL_IF(Type, Value, OptionName)                \
	template <class AutoUnitSelf = Type, class AutoUnitValue = Value> \
	    requires ::auto_unit::internal::UnitWith<                     \
	        AutoUnitSelf, ::auto_unit::Option::OptionName>

// 数 (算術型) を相手にする演算子の頭。
#define AUTO_UNIT_INTERNAL_IF_SCALAR(Type, Value)                             \
	template <class AutoUnitScalar, ::std::same_as<Type> AutoUnitSelf = Type, \
	          class AutoUnitValue = Value>                                    \
	    requires ::auto_unit::internal::UnitWith<                             \
	                 AutoUnitSelf, ::auto_unit::Option::Scalable> &&          \
	             ::std::is_arithmetic_v<AutoUnitScalar>

// friend の中から値を見る。型はいつも Type
// だが、テンプレートの引数を通して書くことで、
// 中の型に無い演算を、使われるまで調べさせない。
#define AUTO_UNIT_INTERNAL_GET(unit) \
	static_cast<const AutoUnitSelf&>(unit).value_
#define AUTO_UNIT_INTERNAL_REF(unit) static_cast<AutoUnitSelf&>(unit).value_

// 値を 1 つ包む型にする印。型の中に書く (関数の中の型には書けない)。
//   AUTO_UNIT_OF(Type, Value, Options)
//     Type    この型の名前
//     Value   中に持つ値の型 (int・float・std::string・自作の型など)。
//             カンマを含む型は、using で別名にしてから渡す。
//     Options 出す機能。auto_unit::Option の名前を | でつなぐ (Additive |
//     Comparable)。省ける。
// 関数や定数は足してよい。メンバ変数は足せない。
#define AUTO_UNIT_OF(Type, Value, ...)                                                                           \
public:                                                                                                          \
	using value_type = Value;                                                                                    \
	static constexpr ::auto_unit::Option kAutoUnitOptions = []                                                   \
	{                                                                                                            \
		using enum ::auto_unit::Option;                                                                          \
		return ::auto_unit::internal::Combine(__VA_ARGS__);                                                      \
	}();                                                                                                         \
                                                                                                                 \
	Type() = default;                                                                                            \
	template <class AutoUnitSelf = Type>                                                                         \
	constexpr explicit(!::auto_unit::internal::HasOption(                                                        \
	    kAutoUnitOptions, ::auto_unit::Option::Implicit)) Type(Value value)                                      \
	    : value_(::std::move(value))                                                                             \
	{                                                                                                            \
	}                                                                                                            \
	constexpr const Value& AsPrimitive() const noexcept { return value_; }                                       \
                                                                                                                 \
	/* 無名の名前空間で使われなかったときに、警告にさせない。 */                      \
	[[maybe_unused]] friend bool operator==(const Type&, const Type&) =                                          \
	    default;                                                                                                 \
                                                                                                                 \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Additive)                                                                 \
	friend constexpr Type operator+(const Type& a, const Type& b)                                                \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v + v);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(AUTO_UNIT_INTERNAL_GET(a) +                                               \
		                               AUTO_UNIT_INTERNAL_GET(b)));                                              \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Additive)                                                                 \
	friend constexpr Type operator-(const Type& a, const Type& b)                                                \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v - v);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(AUTO_UNIT_INTERNAL_GET(a) -                                               \
		                               AUTO_UNIT_INTERNAL_GET(b)));                                              \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Additive)                                                                 \
	friend constexpr Type& operator+=(Type& a, const Type& b)                                                    \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v + v);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		AUTO_UNIT_INTERNAL_REF(a) = static_cast<Value>(                                                          \
		    AUTO_UNIT_INTERNAL_GET(a) + AUTO_UNIT_INTERNAL_GET(b));                                              \
		return a;                                                                                                \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Additive)                                                                 \
	friend constexpr Type& operator-=(Type& a, const Type& b)                                                    \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v - v);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		AUTO_UNIT_INTERNAL_REF(a) = static_cast<Value>(                                                          \
		    AUTO_UNIT_INTERNAL_GET(a) - AUTO_UNIT_INTERNAL_GET(b));                                              \
		return a;                                                                                                \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Additive)                                                                 \
	friend constexpr Type operator+(const Type& a)                                                               \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(+v);                                                                      \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(+AUTO_UNIT_INTERNAL_GET(a)));                                             \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Additive)                                                                 \
	friend constexpr Type operator-(const Type& a)                                                               \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(-v);                                                                      \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(-AUTO_UNIT_INTERNAL_GET(a)));                                             \
	}                                                                                                            \
                                                                                                                 \
	AUTO_UNIT_INTERNAL_IF_SCALAR(Type, Value)                                                                    \
	friend constexpr Type operator*(const Type& a, const AutoUnitScalar& s)                                      \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v * s);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(AUTO_UNIT_INTERNAL_GET(a) * s));                                          \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF_SCALAR(Type, Value)                                                                    \
	friend constexpr Type operator*(const AutoUnitScalar& s, const Type& a)                                      \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(s * v);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(s * AUTO_UNIT_INTERNAL_GET(a)));                                          \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF_SCALAR(Type, Value)                                                                    \
	friend constexpr Type operator/(const Type& a, const AutoUnitScalar& s)                                      \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v / s);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		return Type(static_cast<Value>(AUTO_UNIT_INTERNAL_GET(a) / s));                                          \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF_SCALAR(Type, Value)                                                                    \
	friend constexpr Type& operator*=(Type& a, const AutoUnitScalar& s)                                          \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v * s);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		AUTO_UNIT_INTERNAL_REF(a) =                                                                              \
		    static_cast<Value>(AUTO_UNIT_INTERNAL_GET(a) * s);                                                   \
		return a;                                                                                                \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF_SCALAR(Type, Value)                                                                    \
	friend constexpr Type& operator/=(Type& a, const AutoUnitScalar& s)                                          \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    static_cast<AutoUnitValue>(v / s);                                                                   \
	    }                                                                                                        \
	{                                                                                                            \
		AUTO_UNIT_INTERNAL_REF(a) =                                                                              \
		    static_cast<Value>(AUTO_UNIT_INTERNAL_GET(a) / s);                                                   \
		return a;                                                                                                \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Scalable)                                                                 \
	friend constexpr auto operator/(const Type& a, const Type& b)                                                \
	    requires requires(const AutoUnitValue& v) { v / v; }                                                     \
	{                                                                                                            \
		return AUTO_UNIT_INTERNAL_GET(a) / AUTO_UNIT_INTERNAL_GET(b);                                            \
	}                                                                                                            \
                                                                                                                 \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Comparable)                                                               \
	friend constexpr auto operator<=>(const Type& a, const Type& b)                                              \
	    requires requires(const AutoUnitValue& v) {                                                              \
		    {                                                                                                    \
			    v < v                                                                                            \
		    } -> ::std::convertible_to<bool>;                                                                    \
	    }                                                                                                        \
	{                                                                                                            \
		return ::auto_unit::internal::Compare(AUTO_UNIT_INTERNAL_GET(a),                                         \
		                                      AUTO_UNIT_INTERNAL_GET(b));                                        \
	}                                                                                                            \
                                                                                                                 \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Incrementable)                                                            \
	friend constexpr Type& operator++(Type& a)                                                                   \
	    requires requires(AutoUnitValue& v) { ++v; }                                                             \
	{                                                                                                            \
		++AUTO_UNIT_INTERNAL_REF(a);                                                                             \
		return a;                                                                                                \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Incrementable)                                                            \
	friend constexpr Type operator++(Type& a, int)                                                               \
	    requires requires(AutoUnitValue& v) { ++v; }                                                             \
	{                                                                                                            \
		Type old = a;                                                                                            \
		++AUTO_UNIT_INTERNAL_REF(a);                                                                             \
		return old;                                                                                              \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Incrementable)                                                            \
	friend constexpr Type& operator--(Type& a)                                                                   \
	    requires requires(AutoUnitValue& v) { --v; }                                                             \
	{                                                                                                            \
		--AUTO_UNIT_INTERNAL_REF(a);                                                                             \
		return a;                                                                                                \
	}                                                                                                            \
	AUTO_UNIT_INTERNAL_IF(Type, Value, Incrementable)                                                            \
	friend constexpr Type operator--(Type& a, int)                                                               \
	    requires requires(AutoUnitValue& v) { --v; }                                                             \
	{                                                                                                            \
		Type old = a;                                                                                            \
		--AUTO_UNIT_INTERNAL_REF(a);                                                                             \
		return old;                                                                                              \
	}                                                                                                            \
                                                                                                                 \
	template <class AutoUnitChar, class AutoUnitTraits,                                                          \
	          class AutoUnitSelf = Type>                                                                         \
	    requires ::auto_unit::internal::UnitWith<AutoUnitSelf,                                                   \
	                                             ::auto_unit::Option::Format>                                    \
	friend ::std::basic_ostream<AutoUnitChar, AutoUnitTraits>& operator<<(                                       \
	    ::std::basic_ostream<AutoUnitChar, AutoUnitTraits>& os,                                                  \
	    const Type& unit)                                                                                        \
	{                                                                                                            \
		return os << unit.value_;                                                                                \
	}                                                                                                            \
                                                                                                                 \
private:                                                                                                         \
	/* 呼ばない。この型が出来上がったところで、使い方の間違いを調べさせる。 */ \
	static void AutoUnitCheck() noexcept                                                                         \
	{                                                                                                            \
		::auto_unit::internal::Check<Type>();                                                                    \
	}                                                                                                            \
                                                                                                                 \
	Value value_{};                                                                                              \
                                                                                                                 \
public:

// 1 行で型ごと作る印。関数などを足したいときは、struct の中に AUTO_UNIT_OF
// を書く。
//   AUTO_UNIT(UserId, int, Comparable | Hash);
#define AUTO_UNIT(Type, Value, ...)            \
	struct Type                                \
	{                                          \
		AUTO_UNIT_OF(Type, Value, __VA_ARGS__) \
	}

// Hash を付けた型の std::hash。中の値のハッシュをそのまま返す。
template <::auto_unit::internal::UnitWith<::auto_unit::Option::Hash> T>
struct std::hash<T>
{
	std::size_t operator()(const T& unit) const noexcept(
	    noexcept(std::hash<typename T::value_type>{}(unit.AsPrimitive())))
	{
		return std::hash<typename T::value_type>{}(unit.AsPrimitive());
	}
};

#endif  // AUTO_UNIT_MARKER_H_
