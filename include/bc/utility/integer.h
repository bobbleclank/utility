#ifndef INCLUDE_BC_UTILITY_INTEGER_H
#define INCLUDE_BC_UTILITY_INTEGER_H

#include <compare>
#include <concepts>

namespace bc::utility {

template <std::integral Value, typename Tag>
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

  friend constexpr Integer operator+(Integer lhs, Integer rhs) {
    lhs += rhs;
    return lhs;
  }

  friend constexpr Integer operator-(Integer lhs, Integer rhs) {
    lhs -= rhs;
    return lhs;
  }

  friend std::strong_ordering operator<=>(Integer, Integer) = default;

private:
  Value_type value_ = 0;
};

} // namespace bc::utility

#endif
