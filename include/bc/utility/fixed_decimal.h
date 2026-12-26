#ifndef INCLUDE_BC_UTILITY_FIXED_DECIMAL_H
#define INCLUDE_BC_UTILITY_FIXED_DECIMAL_H

#include <array>
#include <compare>
#include <concepts>
#include <cstddef>
#include <format>
#include <functional>
#include <iosfwd>
#include <limits>
#include <string> // IWYU pragma: keep
#include <string_view>
#include <type_traits>

namespace bc::utility {

namespace detail {

template <typename T>
concept Fixed_decimal_value =
    std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char> &&
    !std::same_as<T, wchar_t> && !std::same_as<T, char8_t> &&
    !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;

template <std::unsigned_integral Unsigned_value>
struct Parts {
  bool negative = false;
  Unsigned_value whole = 0;
  Unsigned_value fraction = 0;
};

template <std::size_t decimals, std::integral Value>
Parts<std::make_unsigned_t<Value>> split(Value value) {
  using Unsigned_value = std::make_unsigned_t<Value>;

  const bool negative = value < 0;
  const auto unsigned_value = static_cast<Unsigned_value>(value);
  const auto magnitude = negative
                             ? static_cast<Unsigned_value>(0 - unsigned_value)
                             : unsigned_value;

  constexpr auto scale = [] {
    constexpr Unsigned_value base = 10;
    Unsigned_value ret = 1;
    for (std::size_t i = 0; i != decimals; ++i)
      ret *= base;
    return ret;
  }();

  const Unsigned_value whole = magnitude / scale;
  const Unsigned_value fraction = magnitude % scale;
  return {.negative = negative, .whole = whole, .fraction = fraction};
}

} // namespace detail

template <detail::Fixed_decimal_value Value, std::size_t decimals, typename Tag>
  requires(decimals > 0 && decimals <= std::numeric_limits<Value>::digits10)
class Fixed_decimal {
public:
  using Value_type = Value;

  static constexpr std::size_t decimal_digits = decimals;

  Fixed_decimal() = default;

  constexpr explicit Fixed_decimal(Value_type value) : value_(value) {}

  constexpr Value_type value() const { return value_; }

  constexpr Fixed_decimal operator+() const { return *this; }

  constexpr Fixed_decimal operator-() const
    requires std::signed_integral<Value_type>
  {
    // Negation promotes types narrower than int
    return Fixed_decimal(static_cast<Value_type>(-value_));
  }

  constexpr Fixed_decimal& operator+=(Fixed_decimal rhs) {
    value_ += rhs.value_;
    return *this;
  }

  constexpr Fixed_decimal& operator-=(Fixed_decimal rhs) {
    value_ -= rhs.value_;
    return *this;
  }

  constexpr Fixed_decimal& operator*=(Value_type rhs) {
    value_ *= rhs;
    return *this;
  }

  constexpr Fixed_decimal& operator/=(Value_type rhs) {
    value_ /= rhs;
    return *this;
  }

  constexpr Fixed_decimal& operator%=(Value_type rhs) {
    value_ %= rhs;
    return *this;
  }

  constexpr Fixed_decimal& operator%=(Fixed_decimal rhs) {
    value_ %= rhs.value_;
    return *this;
  }

  friend constexpr Fixed_decimal operator+(Fixed_decimal lhs,
                                           Fixed_decimal rhs) {
    lhs += rhs;
    return lhs;
  }

  friend constexpr Fixed_decimal operator-(Fixed_decimal lhs,
                                           Fixed_decimal rhs) {
    lhs -= rhs;
    return lhs;
  }

  friend constexpr Fixed_decimal operator*(Fixed_decimal lhs, Value_type rhs) {
    lhs *= rhs;
    return lhs;
  }

  friend constexpr Fixed_decimal operator*(Value_type lhs, Fixed_decimal rhs) {
    rhs *= lhs;
    return rhs;
  }

  friend constexpr Fixed_decimal operator/(Fixed_decimal lhs, Value_type rhs) {
    lhs /= rhs;
    return lhs;
  }

  friend constexpr Value_type operator/(Fixed_decimal lhs, Fixed_decimal rhs) {
    return lhs.value_ / rhs.value_;
  }

  friend constexpr Fixed_decimal operator%(Fixed_decimal lhs, Value_type rhs) {
    lhs %= rhs;
    return lhs;
  }

  friend constexpr Fixed_decimal operator%(Fixed_decimal lhs,
                                           Fixed_decimal rhs) {
    lhs %= rhs;
    return lhs;
  }

  friend std::strong_ordering operator<=>(Fixed_decimal,
                                          Fixed_decimal) = default;

  friend std::ostream& operator<<(std::ostream& os, Fixed_decimal rhs) {
    return os << std::format("{}", rhs);
  }

private:
  Value_type value_ = 0;
};

} // namespace bc::utility

template <bc::utility::detail::Fixed_decimal_value Value, std::size_t decimals,
          typename Tag>
struct std::formatter<bc::utility::Fixed_decimal<Value, decimals, Tag>>
    : std::formatter<std::string_view> {
  template <typename Format_context>
  typename Format_context::iterator
  format(bc::utility::Fixed_decimal<Value, decimals, Tag> d,
         Format_context& ctx) const {
    constexpr std::size_t max_length = std::numeric_limits<Value>::digits10 + 3;
    std::array<char, max_length> buffer = {};
    const auto [negative, whole, fraction] =
        bc::utility::detail::split<decimals>(d.value());
    const char* end =
        std::format_to(buffer.data(), "{}{}.{:0{}}", negative ? "-" : "", whole,
                       fraction, decimals);
    return std::formatter<std::string_view>::format(
        std::string_view(buffer.data(), end), ctx);
  }
};

template <bc::utility::detail::Fixed_decimal_value Value, std::size_t decimals,
          typename Tag>
struct std::hash<bc::utility::Fixed_decimal<Value, decimals, Tag>> {
  std::size_t operator()(
      bc::utility::Fixed_decimal<Value, decimals, Tag> d) const noexcept {
    return std::hash<Value>()(d.value());
  }
};

#endif
