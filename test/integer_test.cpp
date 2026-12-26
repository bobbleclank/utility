#include "bc/utility/integer.h"

#include <concepts>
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

namespace {

struct Tag {};
struct Other_tag {};

template <typename T>
class Integer_test : public testing::Test {};

using Integer_types =
    testing::Types<Integer<std::int16_t, Tag>, Integer<std::uint16_t, Tag>,
                   Integer<std::int32_t, Tag>, Integer<std::uint32_t, Tag>,
                   Integer<std::int64_t, Tag>, Integer<std::uint64_t, Tag>>;

TYPED_TEST_SUITE(Integer_test, Integer_types);

template <typename T>
class Integer_signed_test : public testing::Test {};

using Integer_signed_types =
    testing::Types<Integer<std::int16_t, Tag>, Integer<std::int32_t, Tag>,
                   Integer<std::int64_t, Tag>>;

TYPED_TEST_SUITE(Integer_signed_test, Integer_signed_types);

template <typename T>
concept Valid_integer = requires { typename Integer<T, Tag>; };

template <typename T>
concept Unary_plus_operator = requires(T t) { +t; };

template <typename T>
concept Unary_minus_operator = requires(T t) { -t; };

template <typename L, typename R>
concept Addition_assignment_operator = requires(L l, R r) { l += r; };

template <typename L, typename R>
concept Subtraction_assignment_operator = requires(L l, R r) { l -= r; };

template <typename L, typename R>
concept Multiplication_assignment_operator = requires(L l, R r) { l *= r; };

template <typename L, typename R>
concept Division_assignment_operator = requires(L l, R r) { l /= r; };

template <typename L, typename R>
concept Remainder_assignment_operator = requires(L l, R r) { l %= r; };

template <typename L, typename R>
concept Addition_operator = requires(L l, R r) { l + r; };

template <typename L, typename R>
concept Subtraction_operator = requires(L l, R r) { l - r; };

template <typename L, typename R>
concept Multiplication_operator = requires(L l, R r) { l * r; };

template <typename L, typename R>
concept Division_operator = requires(L l, R r) { l / r; };

template <typename L, typename R>
concept Remainder_operator = requires(L l, R r) { l % r; };

template <typename L, typename R>
concept Equality_operator = requires(L l, R r) { l == r; };

template <typename L, typename R>
concept Three_way_comparison_operator = requires(L l, R r) { l <=> r; };

} // namespace

TEST(Integer, value_constraint) {
  static_assert(Valid_integer<std::int8_t>);
  static_assert(Valid_integer<std::uint8_t>);
  static_assert(Valid_integer<std::int16_t>);
  static_assert(Valid_integer<std::uint16_t>);
  static_assert(Valid_integer<std::int32_t>);
  static_assert(Valid_integer<std::uint32_t>);
  static_assert(Valid_integer<std::int64_t>);
  static_assert(Valid_integer<std::uint64_t>);

  static_assert(!Valid_integer<bool>);
  static_assert(!Valid_integer<char>);
  static_assert(!Valid_integer<wchar_t>);
  static_assert(!Valid_integer<char8_t>);
  static_assert(!Valid_integer<char16_t>);
  static_assert(!Valid_integer<char32_t>);
}

TEST(Integer, value_type) {
  using Int32 = Integer<std::int32_t, Tag>;
  static_assert(std::is_same_v<Int32::Value_type, std::int32_t>);

  using UInt64 = Integer<std::uint64_t, Tag>;
  static_assert(std::is_same_v<UInt64::Value_type, std::uint64_t>);
}

TYPED_TEST(Integer_test, default_constructor) {
  using Value_type = typename TypeParam::Value_type;

  TypeParam i;
  ASSERT_EQ(i.value(), Value_type{0});

  static_assert(TypeParam().value() == Value_type{0});
}

TYPED_TEST(Integer_test, value_constructor) {
  using Value_type = typename TypeParam::Value_type;

  constexpr auto min = std::numeric_limits<Value_type>::min();
  constexpr auto max = std::numeric_limits<Value_type>::max();

  {
    TypeParam i(min);
    ASSERT_EQ(i.value(), min);
  }
  {
    TypeParam i(0);
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i(123);
    ASSERT_EQ(i.value(), Value_type{123});
  }
  {
    TypeParam i(max);
    ASSERT_EQ(i.value(), max);
  }

  static_assert(TypeParam(1).value() == Value_type{1});
}

TYPED_TEST(Integer_signed_test, value_constructor) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(-123);
    ASSERT_EQ(i.value(), Value_type{-123});
  }
  {
    TypeParam i(-1);
    ASSERT_EQ(i.value(), Value_type{-1});
  }
}

TYPED_TEST(Integer_test, conversions) {
  using Value_type = typename TypeParam::Value_type;
  using Other = Integer<Value_type, Other_tag>;

  static_assert(std::is_constructible_v<TypeParam, Value_type>);
  static_assert(!std::is_convertible_v<Value_type, TypeParam>);
  static_assert(!std::is_convertible_v<TypeParam, Value_type>);
  static_assert(!std::is_constructible_v<TypeParam, Other>);
}

TYPED_TEST(Integer_test, unary_plus_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(1);
    ASSERT_EQ((+i).value(), Value_type{1});
  }
  {
    TypeParam i(0);
    ASSERT_EQ((+i).value(), Value_type{0});
  }
  {
    TypeParam i(1);
    static_assert(std::is_same_v<decltype(+i), TypeParam>);
  }

  static_assert((+TypeParam(1)).value() == Value_type{1});
}

TYPED_TEST(Integer_signed_test, unary_minus_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(1);
    ASSERT_EQ((-i).value(), Value_type{-1});
  }
  {
    TypeParam i(-1);
    ASSERT_EQ((-i).value(), Value_type{1});
  }
  {
    TypeParam i(0);
    ASSERT_EQ((-i).value(), Value_type{0});
  }
  {
    TypeParam i(1);
    static_assert(std::is_same_v<decltype(-i), TypeParam>);
  }

  static_assert((-TypeParam(1)).value() == Value_type{-1});
}

TYPED_TEST(Integer_test, addition_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(1);
    i += TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i(2);
    i += TypeParam(0);
    ASSERT_EQ(i.value(), Value_type{2});
  }
  {
    TypeParam i(1);
    i += i;
    ASSERT_EQ(i.value(), Value_type{2});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(&(i += TypeParam(1)), &i);
  }

  static_assert([] {
    TypeParam i(1);
    i += TypeParam(2);
    return i.value();
  }() == Value_type{3});
}

TYPED_TEST(Integer_test, subtraction_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(3);
    i -= TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i(2);
    i -= TypeParam(0);
    ASSERT_EQ(i.value(), Value_type{2});
  }
  {
    TypeParam i(1);
    i -= i;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(&(i -= TypeParam(1)), &i);
  }

  static_assert([] {
    TypeParam i(3);
    i -= TypeParam(2);
    return i.value();
  }() == Value_type{1});
}

TYPED_TEST(Integer_signed_test, subtraction_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  TypeParam i(1);
  i -= TypeParam(3);
  ASSERT_EQ(i.value(), Value_type{-2});
}

TYPED_TEST(Integer_test, multiplication_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(3);
    i *= 2;
    ASSERT_EQ(i.value(), Value_type{6});
  }
  {
    TypeParam i(3);
    i *= 1;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i(3);
    i *= 0;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(&(i *= 1), &i);
  }

  static_assert([] {
    TypeParam i(3);
    i *= 2;
    return i.value();
  }() == Value_type{6});
}

TYPED_TEST(Integer_signed_test, multiplication_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(3);
    i *= -2;
    ASSERT_EQ(i.value(), Value_type{-6});
  }
  {
    TypeParam i(-3);
    i *= 2;
    ASSERT_EQ(i.value(), Value_type{-6});
  }
}

TYPED_TEST(Integer_test, division_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(6);
    i /= 2;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i(7);
    i /= 2;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i(3);
    i /= 1;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i(0);
    i /= 2;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(&(i /= 1), &i);
  }

  static_assert([] {
    TypeParam i(6);
    i /= 2;
    return i.value();
  }() == Value_type{3});
}

TYPED_TEST(Integer_signed_test, division_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(7);
    i /= -2;
    ASSERT_EQ(i.value(), Value_type{-3});
  }
  {
    TypeParam i(-7);
    i /= 2;
    ASSERT_EQ(i.value(), Value_type{-3});
  }
}

TYPED_TEST(Integer_test, remainder_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(6);
    i %= 2;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(7);
    i %= 2;
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i(0);
    i %= 2;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(&(i %= 1), &i);
  }

  {
    TypeParam i(6);
    i %= TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(7);
    i %= TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i(0);
    i %= TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(3);
    i %= i;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(1);
    ASSERT_EQ(&(i %= TypeParam(1)), &i);
  }

  static_assert([] {
    TypeParam i(7);
    i %= 2;
    return i.value();
  }() == Value_type{1});

  static_assert([] {
    TypeParam i(7);
    i %= TypeParam(2);
    return i.value();
  }() == Value_type{1});
}

TYPED_TEST(Integer_signed_test, remainder_assignment_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i(7);
    i %= -2;
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i(-7);
    i %= 2;
    ASSERT_EQ(i.value(), Value_type{-1});
  }

  {
    TypeParam i(7);
    i %= TypeParam(-2);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i(-7);
    i %= TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{-1});
  }
}

TYPED_TEST(Integer_test, addition_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(1) + TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i = TypeParam(2) + TypeParam(0);
    ASSERT_EQ(i.value(), Value_type{2});
  }
  {
    TypeParam i(1);
    TypeParam j(2);
    static_assert(std::is_same_v<decltype(i + j), TypeParam>);
    TypeParam k = i + j;
    ASSERT_EQ(i.value(), Value_type{1});
    ASSERT_EQ(j.value(), Value_type{2});
    ASSERT_EQ(k.value(), Value_type{3});
  }

  static_assert((TypeParam(1) + TypeParam(2)).value() == Value_type{3});
}

TYPED_TEST(Integer_test, subtraction_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(3) - TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i = TypeParam(2) - TypeParam(0);
    ASSERT_EQ(i.value(), Value_type{2});
  }
  {
    TypeParam i(3);
    TypeParam j(2);
    static_assert(std::is_same_v<decltype(i - j), TypeParam>);
    TypeParam k = i - j;
    ASSERT_EQ(i.value(), Value_type{3});
    ASSERT_EQ(j.value(), Value_type{2});
    ASSERT_EQ(k.value(), Value_type{1});
  }

  static_assert((TypeParam(3) - TypeParam(2)).value() == Value_type{1});
}

TYPED_TEST(Integer_signed_test, subtraction_operator) {
  using Value_type = typename TypeParam::Value_type;

  TypeParam i = TypeParam(1) - TypeParam(3);
  ASSERT_EQ(i.value(), Value_type{-2});
}

TYPED_TEST(Integer_test, multiplication_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(3) * 2;
    ASSERT_EQ(i.value(), Value_type{6});
  }
  {
    TypeParam i = TypeParam(3) * 1;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i = TypeParam(3) * 0;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(3);
    static_assert(std::is_same_v<decltype(i * 2), TypeParam>);
    TypeParam j = i * 2;
    ASSERT_EQ(i.value(), Value_type{3});
    ASSERT_EQ(j.value(), Value_type{6});
  }

  {
    TypeParam i = 2 * TypeParam(3);
    ASSERT_EQ(i.value(), Value_type{6});
  }
  {
    TypeParam i = 1 * TypeParam(3);
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i = 0 * TypeParam(3);
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(3);
    static_assert(std::is_same_v<decltype(2 * i), TypeParam>);
    TypeParam j = 2 * i;
    ASSERT_EQ(i.value(), Value_type{3});
    ASSERT_EQ(j.value(), Value_type{6});
  }

  static_assert((TypeParam(3) * 2).value() == Value_type{6});

  static_assert((2 * TypeParam(3)).value() == Value_type{6});
}

TYPED_TEST(Integer_signed_test, multiplication_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(3) * -2;
    ASSERT_EQ(i.value(), Value_type{-6});
  }
  {
    TypeParam i = TypeParam(-3) * 2;
    ASSERT_EQ(i.value(), Value_type{-6});
  }

  {
    TypeParam i = -2 * TypeParam(3);
    ASSERT_EQ(i.value(), Value_type{-6});
  }
  {
    TypeParam i = 2 * TypeParam(-3);
    ASSERT_EQ(i.value(), Value_type{-6});
  }
}

TYPED_TEST(Integer_test, division_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(6) / 2;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i = TypeParam(7) / 2;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i = TypeParam(3) / 1;
    ASSERT_EQ(i.value(), Value_type{3});
  }
  {
    TypeParam i = TypeParam(0) / 2;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(6);
    static_assert(std::is_same_v<decltype(i / 2), TypeParam>);
    TypeParam j = i / 2;
    ASSERT_EQ(i.value(), Value_type{6});
    ASSERT_EQ(j.value(), Value_type{3});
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
    TypeParam i(6);
    TypeParam j(2);
    static_assert(std::is_same_v<decltype(i / j), Value_type>);
    Value_type val = i / j;
    ASSERT_EQ(i.value(), Value_type{6});
    ASSERT_EQ(j.value(), Value_type{2});
    ASSERT_EQ(val, Value_type{3});
  }

  static_assert((TypeParam(6) / 2).value() == Value_type{3});

  static_assert(TypeParam(6) / TypeParam(2) == Value_type{3});
}

TYPED_TEST(Integer_signed_test, division_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(7) / -2;
    ASSERT_EQ(i.value(), Value_type{-3});
  }
  {
    TypeParam i = TypeParam(-7) / 2;
    ASSERT_EQ(i.value(), Value_type{-3});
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

TYPED_TEST(Integer_test, remainder_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(6) % 2;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i = TypeParam(7) % 2;
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i = TypeParam(0) % 2;
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(7);
    static_assert(std::is_same_v<decltype(i % 2), TypeParam>);
    TypeParam j = i % 2;
    ASSERT_EQ(i.value(), Value_type{7});
    ASSERT_EQ(j.value(), Value_type{1});
  }

  {
    TypeParam i = TypeParam(6) % TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i = TypeParam(7) % TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i = TypeParam(0) % TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{0});
  }
  {
    TypeParam i(7);
    TypeParam j(2);
    static_assert(std::is_same_v<decltype(i % j), TypeParam>);
    TypeParam k = i % j;
    ASSERT_EQ(i.value(), Value_type{7});
    ASSERT_EQ(j.value(), Value_type{2});
    ASSERT_EQ(k.value(), Value_type{1});
  }

  static_assert((TypeParam(7) % 2).value() == Value_type{1});

  static_assert((TypeParam(7) % TypeParam(2)).value() == Value_type{1});
}

TYPED_TEST(Integer_signed_test, remainder_operator) {
  using Value_type = typename TypeParam::Value_type;

  {
    TypeParam i = TypeParam(7) % -2;
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i = TypeParam(-7) % 2;
    ASSERT_EQ(i.value(), Value_type{-1});
  }

  {
    TypeParam i = TypeParam(7) % TypeParam(-2);
    ASSERT_EQ(i.value(), Value_type{1});
  }
  {
    TypeParam i = TypeParam(-7) % TypeParam(2);
    ASSERT_EQ(i.value(), Value_type{-1});
  }
}

TYPED_TEST(Integer_test, comparison_operators) {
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

TYPED_TEST(Integer_test, operand_types) {
  using Value_type = typename TypeParam::Value_type;
  using Other = Integer<Value_type, Other_tag>;

  static_assert(Unary_plus_operator<TypeParam>);

  static_assert(Unary_minus_operator<TypeParam> ==
                std::signed_integral<Value_type>);

  static_assert(Addition_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Addition_assignment_operator<TypeParam, Value_type>);
  static_assert(!Addition_assignment_operator<TypeParam, Other>);

  static_assert(Subtraction_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Subtraction_assignment_operator<TypeParam, Value_type>);
  static_assert(!Subtraction_assignment_operator<TypeParam, Other>);

  static_assert(Multiplication_assignment_operator<TypeParam, Value_type>);
  static_assert(!Multiplication_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Multiplication_assignment_operator<TypeParam, Other>);

  static_assert(Division_assignment_operator<TypeParam, Value_type>);
  static_assert(!Division_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Division_assignment_operator<TypeParam, Other>);

  static_assert(Remainder_assignment_operator<TypeParam, Value_type>);
  static_assert(Remainder_assignment_operator<TypeParam, TypeParam>);
  static_assert(!Remainder_assignment_operator<TypeParam, Other>);

  static_assert(Addition_operator<TypeParam, TypeParam>);
  static_assert(!Addition_operator<TypeParam, Value_type>);
  static_assert(!Addition_operator<Value_type, TypeParam>);
  static_assert(!Addition_operator<TypeParam, Other>);

  static_assert(Subtraction_operator<TypeParam, TypeParam>);
  static_assert(!Subtraction_operator<TypeParam, Value_type>);
  static_assert(!Subtraction_operator<Value_type, TypeParam>);
  static_assert(!Subtraction_operator<TypeParam, Other>);

  static_assert(Multiplication_operator<TypeParam, Value_type>);
  static_assert(Multiplication_operator<Value_type, TypeParam>);
  static_assert(!Multiplication_operator<TypeParam, TypeParam>);
  static_assert(!Multiplication_operator<TypeParam, Other>);

  static_assert(Division_operator<TypeParam, Value_type>);
  static_assert(Division_operator<TypeParam, TypeParam>);
  static_assert(!Division_operator<Value_type, TypeParam>);
  static_assert(!Division_operator<TypeParam, Other>);

  static_assert(Remainder_operator<TypeParam, Value_type>);
  static_assert(Remainder_operator<TypeParam, TypeParam>);
  static_assert(!Remainder_operator<Value_type, TypeParam>);
  static_assert(!Remainder_operator<TypeParam, Other>);

  static_assert(Equality_operator<TypeParam, TypeParam>);
  static_assert(!Equality_operator<TypeParam, Value_type>);
  static_assert(!Equality_operator<Value_type, TypeParam>);
  static_assert(!Equality_operator<TypeParam, Other>);

  static_assert(Three_way_comparison_operator<TypeParam, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, Value_type>);
  static_assert(!Three_way_comparison_operator<Value_type, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other>);
}

TYPED_TEST(Integer_test, stream_insertion_operator) {
  {
    std::ostringstream oss;
    oss << TypeParam(123);
    ASSERT_EQ(oss.str(), "123");
  }
  {
    std::ostringstream oss;
    oss << TypeParam(0);
    ASSERT_EQ(oss.str(), "0");
  }
  {
    std::ostringstream oss;
    oss << std::setw(5) << TypeParam(123);
    ASSERT_EQ(oss.str(), "  123");
  }
}

TYPED_TEST(Integer_signed_test, stream_insertion_operator) {
  std::ostringstream oss;
  oss << TypeParam(-123);
  ASSERT_EQ(oss.str(), "-123");
}

TEST(Integer, stream_insertion_operator_8_bit) {
  {
    std::ostringstream oss;
    oss << Integer<std::int8_t, Tag>(65);
    ASSERT_EQ(oss.str(), "65");
  }
  {
    std::ostringstream oss;
    oss << Integer<std::uint8_t, Tag>(65);
    ASSERT_EQ(oss.str(), "65");
  }
}

TYPED_TEST(Integer_test, formatter) {
  ASSERT_EQ(std::format("{}", TypeParam(123)), "123");
  ASSERT_EQ(std::format("{}", TypeParam(0)), "0");
  ASSERT_EQ(std::format("{:5}", TypeParam(123)), "  123");
}

TYPED_TEST(Integer_signed_test, formatter) {
  ASSERT_EQ(std::format("{}", TypeParam(-123)), "-123");
}

TEST(Integer, formatter_8_bit) {
  ASSERT_EQ(std::format("{}", Integer<std::int8_t, Tag>(65)), "65");
  ASSERT_EQ(std::format("{}", Integer<std::uint8_t, Tag>(65)), "65");
}

TYPED_TEST(Integer_test, hash) {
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
