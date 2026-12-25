#ifndef INCLUDE_BC_UTILITY_INTEGER_H
#define INCLUDE_BC_UTILITY_INTEGER_H

#include <compare>
#include <concepts>
#include <cstddef>
#include <format>
#include <functional>
#include <iosfwd>

namespace bc::utility {

namespace detail {

template <typename T>
concept Integer_value =
    std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char> &&
    !std::same_as<T, wchar_t> && !std::same_as<T, char8_t> &&
    !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;

} // namespace detail

template <detail::Integer_value Value, typename Tag>
class Integer {
public:
  using Value_type = Value;

  Integer() = default;

  constexpr explicit Integer(Value_type value) : value_(value) {}

  constexpr Value_type value() const { return value_; }

  constexpr Integer operator+() const { return *this; }

  constexpr Integer operator-() const
    requires std::signed_integral<Value_type>
  {
    // Negation promotes types narrower than int
    return Integer(static_cast<Value_type>(-value_));
  }

  constexpr Integer& operator+=(Integer rhs) {
    value_ += rhs.value_;
    return *this;
  }

  constexpr Integer& operator-=(Integer rhs) {
    value_ -= rhs.value_;
    return *this;
  }

  constexpr Integer& operator*=(Value_type rhs) {
    value_ *= rhs;
    return *this;
  }

  constexpr Integer& operator/=(Value_type rhs) {
    value_ /= rhs;
    return *this;
  }

  constexpr Integer& operator%=(Value_type rhs) {
    value_ %= rhs;
    return *this;
  }

  constexpr Integer& operator%=(Integer rhs) {
    value_ %= rhs.value_;
    return *this;
  }

  friend constexpr Integer operator+(Integer lhs, Integer rhs) {
    lhs += rhs;
    return lhs;
  }

  friend constexpr Integer operator-(Integer lhs, Integer rhs) {
    lhs -= rhs;
    return lhs;
  }

  friend constexpr Integer operator*(Integer lhs, Value_type rhs) {
    lhs *= rhs;
    return lhs;
  }

  friend constexpr Integer operator*(Value_type lhs, Integer rhs) {
    rhs *= lhs;
    return rhs;
  }

  friend constexpr Integer operator/(Integer lhs, Value_type rhs) {
    lhs /= rhs;
    return lhs;
  }

  friend constexpr Value_type operator/(Integer lhs, Integer rhs) {
    return lhs.value_ / rhs.value_;
  }

  friend constexpr Integer operator%(Integer lhs, Value_type rhs) {
    lhs %= rhs;
    return lhs;
  }

  friend constexpr Integer operator%(Integer lhs, Integer rhs) {
    lhs %= rhs;
    return lhs;
  }

  friend std::strong_ordering operator<=>(Integer, Integer) = default;

  friend std::ostream& operator<<(std::ostream& os, Integer rhs) {
    // Unary plus so 8-bit types print as numbers, not characters
    return os << +rhs.value_;
  }

private:
  Value_type value_ = 0;
};

} // namespace bc::utility

template <bc::utility::detail::Integer_value Value, typename Tag>
struct std::formatter<bc::utility::Integer<Value, Tag>>
    : std::formatter<Value> {
  template <typename Format_context>
  typename Format_context::iterator format(bc::utility::Integer<Value, Tag> i,
                                           Format_context& ctx) const {
    return std::formatter<Value>::format(i.value(), ctx);
  }
};

template <bc::utility::detail::Integer_value Value, typename Tag>
struct std::hash<bc::utility::Integer<Value, Tag>> {
  std::size_t operator()(bc::utility::Integer<Value, Tag> i) const noexcept {
    return std::hash<Value>()(i.value());
  }
};

#endif
