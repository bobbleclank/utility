#include "bc/utility/fixed_decimal.h"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

#include <gtest/gtest.h>

using namespace bc::utility;

namespace {

struct Tag {};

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
