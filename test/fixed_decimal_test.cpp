#include "bc/utility/fixed_decimal.h"

#include "operator_concepts.h"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <format>
#include <functional>
#include <iomanip>
#include <limits>
#include <sstream>
#include <type_traits>
#include <unordered_set>

#include <gtest/gtest.h>

using namespace bc::utility;
using namespace bc::utility::test;

namespace {

struct Tag {};
struct Other_tag {};

template <typename T>
class Fixed_decimal_test : public testing::Test {};

using Fixed_decimal_types = testing::Types<
    Fixed_decimal<std::int16_t, 2, Tag>, Fixed_decimal<std::uint16_t, 2, Tag>,
    Fixed_decimal<std::int32_t, 4, Tag>, Fixed_decimal<std::uint32_t, 4, Tag>,
    Fixed_decimal<std::int64_t, 8, Tag>, Fixed_decimal<std::uint64_t, 8, Tag>>;

TYPED_TEST_SUITE(Fixed_decimal_test, Fixed_decimal_types);

template <typename T>
class Fixed_decimal_signed_test : public testing::Test {};

using Fixed_decimal_signed_types =
    testing::Types<Fixed_decimal<std::int16_t, 2, Tag>,
                   Fixed_decimal<std::int32_t, 4, Tag>,
                   Fixed_decimal<std::int64_t, 8, Tag>>;

TYPED_TEST_SUITE(Fixed_decimal_signed_test, Fixed_decimal_signed_types);

template <typename T, std::size_t decimals>
concept Valid_fixed_decimal =
    requires { typename Fixed_decimal<T, decimals, Tag>; };

} // namespace

TEST(Fixed_decimal, value_constraint) {
  static_assert(Valid_fixed_decimal<std::int8_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint8_t, 1>);
  static_assert(Valid_fixed_decimal<std::int16_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint16_t, 1>);
  static_assert(Valid_fixed_decimal<std::int32_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint32_t, 1>);
  static_assert(Valid_fixed_decimal<std::int64_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint64_t, 1>);

  static_assert(!Valid_fixed_decimal<bool, 1>);
  static_assert(!Valid_fixed_decimal<char, 1>);
  static_assert(!Valid_fixed_decimal<wchar_t, 1>);
  static_assert(!Valid_fixed_decimal<char8_t, 1>);
  static_assert(!Valid_fixed_decimal<char16_t, 1>);
  static_assert(!Valid_fixed_decimal<char32_t, 1>);
}

TEST(Fixed_decimal, decimals_constraint) {
  static_assert(Valid_fixed_decimal<std::int8_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint8_t, 1>);
  static_assert(Valid_fixed_decimal<std::int16_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint16_t, 1>);
  static_assert(Valid_fixed_decimal<std::int32_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint32_t, 1>);
  static_assert(Valid_fixed_decimal<std::int64_t, 1>);
  static_assert(Valid_fixed_decimal<std::uint64_t, 1>);

  static_assert(Valid_fixed_decimal<std::int8_t, 2>);
  static_assert(Valid_fixed_decimal<std::uint8_t, 2>);
  static_assert(Valid_fixed_decimal<std::int16_t, 4>);
  static_assert(Valid_fixed_decimal<std::uint16_t, 4>);
  static_assert(Valid_fixed_decimal<std::int32_t, 9>);
  static_assert(Valid_fixed_decimal<std::uint32_t, 9>);
  static_assert(Valid_fixed_decimal<std::int64_t, 18>);
  static_assert(Valid_fixed_decimal<std::uint64_t, 19>);

  static_assert(!Valid_fixed_decimal<std::int8_t, 0>);
  static_assert(!Valid_fixed_decimal<std::uint8_t, 0>);
  static_assert(!Valid_fixed_decimal<std::int16_t, 0>);
  static_assert(!Valid_fixed_decimal<std::uint16_t, 0>);
  static_assert(!Valid_fixed_decimal<std::int32_t, 0>);
  static_assert(!Valid_fixed_decimal<std::uint32_t, 0>);
  static_assert(!Valid_fixed_decimal<std::int64_t, 0>);
  static_assert(!Valid_fixed_decimal<std::uint64_t, 0>);

  static_assert(!Valid_fixed_decimal<std::int8_t, 3>);
  static_assert(!Valid_fixed_decimal<std::uint8_t, 3>);
  static_assert(!Valid_fixed_decimal<std::int16_t, 5>);
  static_assert(!Valid_fixed_decimal<std::uint16_t, 5>);
  static_assert(!Valid_fixed_decimal<std::int32_t, 10>);
  static_assert(!Valid_fixed_decimal<std::uint32_t, 10>);
  static_assert(!Valid_fixed_decimal<std::int64_t, 19>);
  static_assert(!Valid_fixed_decimal<std::uint64_t, 20>);
}

TEST(Fixed_decimal, value_type) {
  using Decimal32 = Fixed_decimal<std::int32_t, 4, Tag>;
  static_assert(std::is_same_v<Decimal32::Value_type, std::int32_t>);

  using UDecimal64 = Fixed_decimal<std::uint64_t, 8, Tag>;
  static_assert(std::is_same_v<UDecimal64::Value_type, std::uint64_t>);
}

TEST(Fixed_decimal, decimal_digits) {
  using Decimal32 = Fixed_decimal<std::int32_t, 4, Tag>;
  static_assert(Decimal32::decimal_digits == 4);

  using UDecimal64 = Fixed_decimal<std::uint64_t, 8, Tag>;
  static_assert(UDecimal64::decimal_digits == 8);
}

TYPED_TEST(Fixed_decimal_test, default_constructor) {
  using Value_type = typename TypeParam::Value_type;

  TypeParam d;
  ASSERT_EQ(d.value(), Value_type{0});

  static_assert(TypeParam().value() == Value_type{0});
}

TYPED_TEST(Fixed_decimal_test, value_constructor) {
  using Value_type = typename TypeParam::Value_type;

  constexpr auto min = std::numeric_limits<Value_type>::min();
  constexpr auto max = std::numeric_limits<Value_type>::max();

  {
    TypeParam d(min);
    ASSERT_EQ(d.value(), min);
  }
  {
    TypeParam d(0);
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d(123);
    ASSERT_EQ(d.value(), Value_type{123});
  }
  {
    TypeParam d(max);
    ASSERT_EQ(d.value(), max);
  }

  static_assert(TypeParam(1).value() == Value_type{1});
}

TYPED_TEST(Fixed_decimal_signed_test, value_constructor) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(-123);
    ASSERT_EQ(d.value(), Value_type{-123});
  }
  {
    TypeParam d(-1);
    ASSERT_EQ(d.value(), Value_type{-1});
  }
}

TYPED_TEST(Fixed_decimal_test, conversions) {
  using Value_type = typename TypeParam::Value_type;
  constexpr auto decimal_digits = TypeParam::decimal_digits;
  using Other = Fixed_decimal<Value_type, decimal_digits, Other_tag>;
  using Other_decimals = Fixed_decimal<Value_type, decimal_digits + 1, Tag>;

  static_assert(std::is_constructible_v<TypeParam, Value_type>);
  static_assert(!std::is_convertible_v<Value_type, TypeParam>);
  static_assert(!std::is_convertible_v<TypeParam, Value_type>);
  static_assert(!std::is_constructible_v<TypeParam, Other>);
  static_assert(!std::is_constructible_v<TypeParam, Other_decimals>);
  static_assert(!std::is_constructible_v<Other_decimals, TypeParam>);
}

TYPED_TEST(Fixed_decimal_test, unary_plus_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(1);
    ASSERT_EQ((+d).value(), Value_type{1});
  }
  {
    TypeParam d(0);
    ASSERT_EQ((+d).value(), Value_type{0});
  }
  {
    TypeParam d(1);
    static_assert(std::is_same_v<decltype(+d), TypeParam>);
  }

  static_assert((+TypeParam(1)).value() == Value_type{1});
}

TYPED_TEST(Fixed_decimal_signed_test, unary_minus_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(1);
    ASSERT_EQ((-d).value(), Value_type{-1});
  }
  {
    TypeParam d(-1);
    ASSERT_EQ((-d).value(), Value_type{1});
  }
  {
    TypeParam d(0);
    ASSERT_EQ((-d).value(), Value_type{0});
  }
  {
    TypeParam d(1);
    static_assert(std::is_same_v<decltype(-d), TypeParam>);
  }

  static_assert((-TypeParam(1)).value() == Value_type{-1});
}

TYPED_TEST(Fixed_decimal_test, addition_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(1);
    d += TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d(2);
    d += TypeParam(0);
    ASSERT_EQ(d.value(), Value_type{2});
  }
  {
    TypeParam d(1);
    d += d;
    ASSERT_EQ(d.value(), Value_type{2});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(&(d += TypeParam(1)), &d);
  }

  static_assert([] {
    TypeParam d(1);
    d += TypeParam(2);
    return d.value();
  }() == Value_type{3});
}

TYPED_TEST(Fixed_decimal_test, subtraction_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(3);
    d -= TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d(2);
    d -= TypeParam(0);
    ASSERT_EQ(d.value(), Value_type{2});
  }
  {
    TypeParam d(1);
    d -= d;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(&(d -= TypeParam(1)), &d);
  }

  static_assert([] {
    TypeParam d(3);
    d -= TypeParam(2);
    return d.value();
  }() == Value_type{1});
}

TYPED_TEST(Fixed_decimal_signed_test, subtraction_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  TypeParam d(1);
  d -= TypeParam(3);
  ASSERT_EQ(d.value(), Value_type{-2});
}

TYPED_TEST(Fixed_decimal_test, multiplication_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(3);
    d *= 2;
    ASSERT_EQ(d.value(), Value_type{6});
  }
  {
    TypeParam d(3);
    d *= 1;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d(3);
    d *= 0;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(&(d *= 1), &d);
  }

  static_assert([] {
    TypeParam d(3);
    d *= 2;
    return d.value();
  }() == Value_type{6});
}

TYPED_TEST(Fixed_decimal_signed_test, multiplication_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(3);
    d *= -2;
    ASSERT_EQ(d.value(), Value_type{-6});
  }
  {
    TypeParam d(-3);
    d *= 2;
    ASSERT_EQ(d.value(), Value_type{-6});
  }
}

TYPED_TEST(Fixed_decimal_test, division_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(6);
    d /= 2;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d(7);
    d /= 2;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d(3);
    d /= 1;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d(0);
    d /= 2;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(&(d /= 1), &d);
  }

  static_assert([] {
    TypeParam d(6);
    d /= 2;
    return d.value();
  }() == Value_type{3});
}

TYPED_TEST(Fixed_decimal_signed_test, division_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(7);
    d /= -2;
    ASSERT_EQ(d.value(), Value_type{-3});
  }
  {
    TypeParam d(-7);
    d /= 2;
    ASSERT_EQ(d.value(), Value_type{-3});
  }
}

TYPED_TEST(Fixed_decimal_test, remainder_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(6);
    d %= 2;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(7);
    d %= 2;
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d(0);
    d %= 2;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(&(d %= 1), &d);
  }

  {
    TypeParam d(6);
    d %= TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(7);
    d %= TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d(0);
    d %= TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(3);
    d %= d;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(1);
    ASSERT_EQ(&(d %= TypeParam(1)), &d);
  }

  static_assert([] {
    TypeParam d(7);
    d %= 2;
    return d.value();
  }() == Value_type{1});

  static_assert([] {
    TypeParam d(7);
    d %= TypeParam(2);
    return d.value();
  }() == Value_type{1});
}

TYPED_TEST(Fixed_decimal_signed_test, remainder_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d(7);
    d %= -2;
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d(-7);
    d %= 2;
    ASSERT_EQ(d.value(), Value_type{-1});
  }

  {
    TypeParam d(7);
    d %= TypeParam(-2);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d(-7);
    d %= TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{-1});
  }
}

TYPED_TEST(Fixed_decimal_test, addition_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(1) + TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d = TypeParam(2) + TypeParam(0);
    ASSERT_EQ(d.value(), Value_type{2});
  }
  {
    TypeParam d(1);
    TypeParam e(2);
    static_assert(std::is_same_v<decltype(d + e), TypeParam>);
    TypeParam f = d + e;
    ASSERT_EQ(d.value(), Value_type{1});
    ASSERT_EQ(e.value(), Value_type{2});
    ASSERT_EQ(f.value(), Value_type{3});
  }

  static_assert((TypeParam(1) + TypeParam(2)).value() == Value_type{3});
}

TYPED_TEST(Fixed_decimal_test, subtraction_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(3) - TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d = TypeParam(2) - TypeParam(0);
    ASSERT_EQ(d.value(), Value_type{2});
  }
  {
    TypeParam d(3);
    TypeParam e(2);
    static_assert(std::is_same_v<decltype(d - e), TypeParam>);
    TypeParam f = d - e;
    ASSERT_EQ(d.value(), Value_type{3});
    ASSERT_EQ(e.value(), Value_type{2});
    ASSERT_EQ(f.value(), Value_type{1});
  }

  static_assert((TypeParam(3) - TypeParam(2)).value() == Value_type{1});
}

TYPED_TEST(Fixed_decimal_signed_test, subtraction_operator) {
  using Value_type = typename TypeParam::Value_type;

  TypeParam d = TypeParam(1) - TypeParam(3);
  ASSERT_EQ(d.value(), Value_type{-2});
}

TYPED_TEST(Fixed_decimal_test, multiplication_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(3) * 2;
    ASSERT_EQ(d.value(), Value_type{6});
  }
  {
    TypeParam d = TypeParam(3) * 1;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d = TypeParam(3) * 0;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(3);
    static_assert(std::is_same_v<decltype(d * 2), TypeParam>);
    TypeParam e = d * 2;
    ASSERT_EQ(d.value(), Value_type{3});
    ASSERT_EQ(e.value(), Value_type{6});
  }

  {
    TypeParam d = 2 * TypeParam(3);
    ASSERT_EQ(d.value(), Value_type{6});
  }
  {
    TypeParam d = 1 * TypeParam(3);
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d = 0 * TypeParam(3);
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(3);
    static_assert(std::is_same_v<decltype(2 * d), TypeParam>);
    TypeParam e = 2 * d;
    ASSERT_EQ(d.value(), Value_type{3});
    ASSERT_EQ(e.value(), Value_type{6});
  }

  static_assert((TypeParam(3) * 2).value() == Value_type{6});

  static_assert((2 * TypeParam(3)).value() == Value_type{6});
}

TYPED_TEST(Fixed_decimal_signed_test, multiplication_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(3) * -2;
    ASSERT_EQ(d.value(), Value_type{-6});
  }
  {
    TypeParam d = TypeParam(-3) * 2;
    ASSERT_EQ(d.value(), Value_type{-6});
  }

  {
    TypeParam d = -2 * TypeParam(3);
    ASSERT_EQ(d.value(), Value_type{-6});
  }
  {
    TypeParam d = 2 * TypeParam(-3);
    ASSERT_EQ(d.value(), Value_type{-6});
  }
}

TYPED_TEST(Fixed_decimal_test, division_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(6) / 2;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d = TypeParam(7) / 2;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d = TypeParam(3) / 1;
    ASSERT_EQ(d.value(), Value_type{3});
  }
  {
    TypeParam d = TypeParam(0) / 2;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(6);
    static_assert(std::is_same_v<decltype(d / 2), TypeParam>);
    TypeParam e = d / 2;
    ASSERT_EQ(d.value(), Value_type{6});
    ASSERT_EQ(e.value(), Value_type{3});
  }

  {
    Value_type val = TypeParam(6) / TypeParam(2);
    ASSERT_EQ(val, Value_type{3});
  }
  {
    Value_type val = TypeParam(7) / TypeParam(2);
    ASSERT_EQ(val, Value_type{3});
  }
  {
    Value_type val = TypeParam(3) / TypeParam(1);
    ASSERT_EQ(val, Value_type{3});
  }
  {
    Value_type val = TypeParam(0) / TypeParam(2);
    ASSERT_EQ(val, Value_type{0});
  }
  {
    TypeParam d(6);
    TypeParam e(2);
    static_assert(std::is_same_v<decltype(d / e), Value_type>);
    Value_type val = d / e;
    ASSERT_EQ(d.value(), Value_type{6});
    ASSERT_EQ(e.value(), Value_type{2});
    ASSERT_EQ(val, Value_type{3});
  }

  static_assert((TypeParam(6) / 2).value() == Value_type{3});

  static_assert(TypeParam(6) / TypeParam(2) == Value_type{3});
}

TYPED_TEST(Fixed_decimal_signed_test, division_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(7) / -2;
    ASSERT_EQ(d.value(), Value_type{-3});
  }
  {
    TypeParam d = TypeParam(-7) / 2;
    ASSERT_EQ(d.value(), Value_type{-3});
  }

  {
    Value_type val = TypeParam(7) / TypeParam(-2);
    ASSERT_EQ(val, Value_type{-3});
  }
  {
    Value_type val = TypeParam(-7) / TypeParam(2);
    ASSERT_EQ(val, Value_type{-3});
  }
}

TYPED_TEST(Fixed_decimal_test, remainder_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(6) % 2;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d = TypeParam(7) % 2;
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d = TypeParam(0) % 2;
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(7);
    static_assert(std::is_same_v<decltype(d % 2), TypeParam>);
    TypeParam e = d % 2;
    ASSERT_EQ(d.value(), Value_type{7});
    ASSERT_EQ(e.value(), Value_type{1});
  }

  {
    TypeParam d = TypeParam(6) % TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d = TypeParam(7) % TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d = TypeParam(0) % TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{0});
  }
  {
    TypeParam d(7);
    TypeParam e(2);
    static_assert(std::is_same_v<decltype(d % e), TypeParam>);
    TypeParam f = d % e;
    ASSERT_EQ(d.value(), Value_type{7});
    ASSERT_EQ(e.value(), Value_type{2});
    ASSERT_EQ(f.value(), Value_type{1});
  }

  static_assert((TypeParam(7) % 2).value() == Value_type{1});

  static_assert((TypeParam(7) % TypeParam(2)).value() == Value_type{1});
}

TYPED_TEST(Fixed_decimal_signed_test, remainder_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam d = TypeParam(7) % -2;
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d = TypeParam(-7) % 2;
    ASSERT_EQ(d.value(), Value_type{-1});
  }

  {
    TypeParam d = TypeParam(7) % TypeParam(-2);
    ASSERT_EQ(d.value(), Value_type{1});
  }
  {
    TypeParam d = TypeParam(-7) % TypeParam(2);
    ASSERT_EQ(d.value(), Value_type{-1});
  }
}

TYPED_TEST(Fixed_decimal_test, comparison_operators) {
  TypeParam low(1);
  TypeParam high(2);

  ASSERT_TRUE(low == low);
  ASSERT_FALSE(low == high);
  ASSERT_FALSE(high == low);
  ASSERT_TRUE(high == high);

  ASSERT_FALSE(low != low);
  ASSERT_TRUE(low != high);
  ASSERT_TRUE(high != low);
  ASSERT_FALSE(high != high);

  ASSERT_FALSE(low < low);
  ASSERT_TRUE(low < high);
  ASSERT_FALSE(high < low);
  ASSERT_FALSE(high < high);

  ASSERT_FALSE(low > low);
  ASSERT_FALSE(low > high);
  ASSERT_TRUE(high > low);
  ASSERT_FALSE(high > high);

  ASSERT_TRUE(low <= low);
  ASSERT_TRUE(low <= high);
  ASSERT_FALSE(high <= low);
  ASSERT_TRUE(high <= high);

  ASSERT_TRUE(low >= low);
  ASSERT_FALSE(low >= high);
  ASSERT_TRUE(high >= low);
  ASSERT_TRUE(high >= high);

  static_assert(TypeParam(1) == TypeParam(1));
  static_assert(TypeParam(1) < TypeParam(2));
}

TYPED_TEST(Fixed_decimal_test, operand_types) {
  using Value_type = typename TypeParam::Value_type;
  constexpr auto decimal_digits = TypeParam::decimal_digits;
  using Other = Fixed_decimal<Value_type, decimal_digits, Other_tag>;
  using Other_decimals = Fixed_decimal<Value_type, decimal_digits + 1, Tag>;

  static_assert(Unary_plus_operator<TypeParam>);

  static_assert(Unary_minus_operator<TypeParam> ==
                std::signed_integral<Value_type>);

  static_assert(Addition_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Addition_assignment_operator<TypeParam, Value_type>);
  static_assert(!Addition_assignment_operator<TypeParam, Other>);
  static_assert(!Addition_assignment_operator<TypeParam, Other_decimals>);

  static_assert(Subtraction_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Subtraction_assignment_operator<TypeParam, Value_type>);
  static_assert(!Subtraction_assignment_operator<TypeParam, Other>);
  static_assert(!Subtraction_assignment_operator<TypeParam, Other_decimals>);

  static_assert(Multiplication_assignment_operator<TypeParam, Value_type>);
  static_assert(!Multiplication_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Multiplication_assignment_operator<TypeParam, Other>);
  static_assert(!Multiplication_assignment_operator<TypeParam, Other_decimals>);

  static_assert(Division_assignment_operator<TypeParam, Value_type>);
  static_assert(!Division_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Division_assignment_operator<TypeParam, Other>);
  static_assert(!Division_assignment_operator<TypeParam, Other_decimals>);

  static_assert(Remainder_assignment_operator<TypeParam, Value_type>);
  static_assert(Remainder_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Remainder_assignment_operator<TypeParam, Other>);
  static_assert(!Remainder_assignment_operator<TypeParam, Other_decimals>);

  static_assert(Addition_operator<TypeParam, TypeParam>);
  static_assert(!Addition_operator<TypeParam, Value_type>);
  static_assert(!Addition_operator<Value_type, TypeParam>);
  static_assert(!Addition_operator<TypeParam, Other>);
  static_assert(!Addition_operator<TypeParam, Other_decimals>);

  static_assert(Subtraction_operator<TypeParam, TypeParam>);
  static_assert(!Subtraction_operator<TypeParam, Value_type>);
  static_assert(!Subtraction_operator<Value_type, TypeParam>);
  static_assert(!Subtraction_operator<TypeParam, Other>);
  static_assert(!Subtraction_operator<TypeParam, Other_decimals>);

  static_assert(Multiplication_operator<TypeParam, Value_type>);
  static_assert(Multiplication_operator<Value_type, TypeParam>);
  static_assert(!Multiplication_operator<TypeParam, TypeParam>);
  static_assert(!Multiplication_operator<TypeParam, Other>);
  static_assert(!Multiplication_operator<TypeParam, Other_decimals>);

  static_assert(Division_operator<TypeParam, Value_type>);
  static_assert(Division_operator<TypeParam, TypeParam>);
  static_assert(!Division_operator<Value_type, TypeParam>);
  static_assert(!Division_operator<TypeParam, Other>);
  static_assert(!Division_operator<TypeParam, Other_decimals>);

  static_assert(Remainder_operator<TypeParam, Value_type>);
  static_assert(Remainder_operator<TypeParam, TypeParam>);
  static_assert(!Remainder_operator<Value_type, TypeParam>);
  static_assert(!Remainder_operator<TypeParam, Other>);
  static_assert(!Remainder_operator<TypeParam, Other_decimals>);

  static_assert(Equality_operator<TypeParam, TypeParam>);
  static_assert(!Equality_operator<TypeParam, Value_type>);
  static_assert(!Equality_operator<Value_type, TypeParam>);
  static_assert(!Equality_operator<TypeParam, Other>);
  static_assert(!Equality_operator<TypeParam, Other_decimals>);

  static_assert(Three_way_comparison_operator<TypeParam, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, Value_type>);
  static_assert(!Three_way_comparison_operator<Value_type, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other_decimals>);
}

TEST(Fixed_decimal, stream_insertion_operator) {
  using Decimal32 = Fixed_decimal<std::int32_t, 2, Tag>;

  {
    std::ostringstream oss;
    oss << Decimal32(12345);
    ASSERT_EQ(oss.str(), "123.45");
  }
  {
    std::ostringstream oss;
    oss << Decimal32(-12345);
    ASSERT_EQ(oss.str(), "-123.45");
  }
  {
    std::ostringstream oss;
    oss << std::setw(8) << Decimal32(12345);
    ASSERT_EQ(oss.str(), "  123.45");
  }
}

TEST(Fixed_decimal, stream_insertion_operator_8_bit) {
  {
    std::ostringstream oss;
    oss << Fixed_decimal<std::int8_t, 2, Tag>(65);
    ASSERT_EQ(oss.str(), "0.65");
  }
  {
    std::ostringstream oss;
    oss << Fixed_decimal<std::uint8_t, 2, Tag>(65);
    ASSERT_EQ(oss.str(), "0.65");
  }
}

TEST(Fixed_decimal, formatter) {
  using Decimal32 = Fixed_decimal<std::int32_t, 2, Tag>;

  ASSERT_EQ(std::format("{}", Decimal32(12345)), "123.45");
  ASSERT_EQ(std::format("{}", Decimal32(300)), "3.00");
  ASSERT_EQ(std::format("{}", Decimal32(5)), "0.05");
  ASSERT_EQ(std::format("{}", Decimal32(0)), "0.00");
  ASSERT_EQ(std::format("{}", Decimal32(-12345)), "-123.45");
  ASSERT_EQ(std::format("{}", Decimal32(-5)), "-0.05");
  ASSERT_EQ(std::format("{:8}", Decimal32(12345)), "123.45  ");
  ASSERT_EQ(std::format("{:>8}", Decimal32(12345)), "  123.45");
}

TEST(Fixed_decimal, formatter_8_bit) {
  {
    using Decimal8 = Fixed_decimal<std::int8_t, 1, Tag>;
    constexpr auto min = std::numeric_limits<Decimal8::Value_type>::min();
    ASSERT_EQ(std::format("{}", Decimal8(min)), "-12.8");
  }
  {
    using Decimal8 = Fixed_decimal<std::int8_t, 2, Tag>;
    constexpr auto max = std::numeric_limits<Decimal8::Value_type>::max();
    ASSERT_EQ(std::format("{}", Decimal8(max)), "1.27");
  }
  {
    using UDecimal8 = Fixed_decimal<std::uint8_t, 2, Tag>;
    constexpr auto max = std::numeric_limits<UDecimal8::Value_type>::max();
    ASSERT_EQ(std::format("{}", UDecimal8(max)), "2.55");
  }
  {
    using Decimal8 = Fixed_decimal<std::int8_t, 2, Tag>;
    ASSERT_EQ(std::format("{}", Decimal8(65)), "0.65");
  }
  {
    using UDecimal8 = Fixed_decimal<std::uint8_t, 2, Tag>;
    ASSERT_EQ(std::format("{}", UDecimal8(65)), "0.65");
  }
}

TEST(Fixed_decimal, formatter_16_bit) {
  {
    using Decimal16 = Fixed_decimal<std::int16_t, 1, Tag>;
    constexpr auto min = std::numeric_limits<Decimal16::Value_type>::min();
    ASSERT_EQ(std::format("{}", Decimal16(min)), "-3276.8");
  }
  {
    using Decimal16 = Fixed_decimal<std::int16_t, 4, Tag>;
    constexpr auto max = std::numeric_limits<Decimal16::Value_type>::max();
    ASSERT_EQ(std::format("{}", Decimal16(max)), "3.2767");
  }
  {
    using UDecimal16 = Fixed_decimal<std::uint16_t, 4, Tag>;
    constexpr auto max = std::numeric_limits<UDecimal16::Value_type>::max();
    ASSERT_EQ(std::format("{}", UDecimal16(max)), "6.5535");
  }
}

TEST(Fixed_decimal, formatter_32_bit) {
  {
    using Decimal32 = Fixed_decimal<std::int32_t, 1, Tag>;
    constexpr auto min = std::numeric_limits<Decimal32::Value_type>::min();
    ASSERT_EQ(std::format("{}", Decimal32(min)), "-214748364.8");
  }
  {
    using Decimal32 = Fixed_decimal<std::int32_t, 9, Tag>;
    constexpr auto max = std::numeric_limits<Decimal32::Value_type>::max();
    ASSERT_EQ(std::format("{}", Decimal32(max)), "2.147483647");
  }
  {
    using UDecimal32 = Fixed_decimal<std::uint32_t, 9, Tag>;
    constexpr auto max = std::numeric_limits<UDecimal32::Value_type>::max();
    ASSERT_EQ(std::format("{}", UDecimal32(max)), "4.294967295");
  }
}

TEST(Fixed_decimal, formatter_64_bit) {
  {
    using Decimal64 = Fixed_decimal<std::int64_t, 1, Tag>;
    constexpr auto min = std::numeric_limits<Decimal64::Value_type>::min();
    ASSERT_EQ(std::format("{}", Decimal64(min)), "-922337203685477580.8");
  }
  {
    using Decimal64 = Fixed_decimal<std::int64_t, 18, Tag>;
    constexpr auto max = std::numeric_limits<Decimal64::Value_type>::max();
    ASSERT_EQ(std::format("{}", Decimal64(max)), "9.223372036854775807");
  }
  {
    using UDecimal64 = Fixed_decimal<std::uint64_t, 19, Tag>;
    constexpr auto max = std::numeric_limits<UDecimal64::Value_type>::max();
    ASSERT_EQ(std::format("{}", UDecimal64(max)), "1.8446744073709551615");
  }
}

TYPED_TEST(Fixed_decimal_test, hash) {
  using Value_type = typename TypeParam::Value_type;

  {
    ASSERT_EQ(std::hash<TypeParam>()(TypeParam(1)),
              std::hash<Value_type>()(Value_type{1}));
  }
  {
    std::unordered_set<TypeParam> s;
    s.insert(TypeParam(1));
    ASSERT_NE(s.find(TypeParam(1)), s.end());
    ASSERT_EQ(s.find(TypeParam(2)), s.end());
  }
}
