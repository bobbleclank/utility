#ifndef INCLUDE_BC_UTILITY_FIXED_DECIMAL_H
#define INCLUDE_BC_UTILITY_FIXED_DECIMAL_H

#include <compare>
#include <concepts>
#include <cstddef>
#include <limits>

namespace bc::utility {

template <std::integral Value, std::size_t decimals, typename Tag>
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

  friend std::strong_ordering operator<=>(Fixed_decimal,
                                          Fixed_decimal) = default;

private:
  Value_type value_ = 0;
};

} // namespace bc::utility

#endif
