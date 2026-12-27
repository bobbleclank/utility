#include "bc/utility/inplace_string.h"

#include <cstddef>
#include <string>
#include <string_view>

#include <gtest/gtest.h>

using namespace bc::utility;
using namespace std::string_view_literals;

namespace {

struct Tag {};

template <typename T>
class Inplace_string_test : public testing::Test {};

using Inplace_string_types =
    testing::Types<Inplace_string<4, Tag>, Inplace_string<20, Tag>>;

TYPED_TEST_SUITE(Inplace_string_test, Inplace_string_types);

template <typename T>
using Inplace_string_DeathTest = Inplace_string_test<T>;

TYPED_TEST_SUITE(Inplace_string_DeathTest, Inplace_string_types);

template <std::size_t capacity>
concept Valid_inplace_string =
    requires { typename Inplace_string<capacity, Tag>; };

} // namespace

TEST(Inplace_string, capacity_constraint) {
  static_assert(Valid_inplace_string<1>);
  static_assert(Valid_inplace_string<4>);
  static_assert(Valid_inplace_string<20>);
  static_assert(Valid_inplace_string<255>);

  static_assert(!Valid_inplace_string<0>);
  static_assert(!Valid_inplace_string<256>);
}

TYPED_TEST(Inplace_string_test, default_constructor) {
  TypeParam s;
  ASSERT_EQ(s.view(), "");

  static_assert(TypeParam().view() == "");
}

TYPED_TEST(Inplace_string_test, string_view_constructor) {
  {
    TypeParam s("");
    ASSERT_EQ(s.view(), "");
  }
  {
    TypeParam s("AB");
    ASSERT_EQ(s.view(), "AB");
  }
  {
    std::string str(TypeParam::max_size(), 'A');
    TypeParam s(str);
    ASSERT_EQ(s.view(), str);
  }
  {
    TypeParam s("A B ");
    ASSERT_EQ(s.view(), "A B ");
  }
  {
    TypeParam s("A\0B\0"sv);
    ASSERT_EQ(s.view(), "A\0B\0"sv);
  }

  static_assert(TypeParam("AB").view() == "AB");
}

TYPED_TEST(Inplace_string_DeathTest, string_view_constructor) {
  std::string str(TypeParam::max_size() + 1, 'A');
  ASSERT_DEATH(TypeParam s(str), "");
}

TYPED_TEST(Inplace_string_test, size) {
  {
    TypeParam s;
    ASSERT_EQ(s.size(), std::size_t{0});
  }
  {
    TypeParam s("");
    ASSERT_EQ(s.size(), std::size_t{0});
  }
  {
    TypeParam s("A");
    ASSERT_EQ(s.size(), std::size_t{1});
  }
  {
    std::string str(TypeParam::max_size(), 'A');
    TypeParam s(str);
    ASSERT_EQ(s.size(), TypeParam::max_size());
  }

  static_assert(TypeParam("AB").size() == std::size_t{2});
}

TEST(Inplace_string, max_size) {
  using String1 = Inplace_string<1, Tag>;
  static_assert(String1::max_size() == 1);

  using String4 = Inplace_string<4, Tag>;
  static_assert(String4::max_size() == 4);

  using String20 = Inplace_string<20, Tag>;
  static_assert(String20::max_size() == 20);

  using String255 = Inplace_string<255, Tag>;
  static_assert(String255::max_size() == 255);
}

TYPED_TEST(Inplace_string_test, empty) {
  {
    TypeParam s;
    ASSERT_TRUE(s.empty());
  }
  {
    TypeParam s("");
    ASSERT_TRUE(s.empty());
  }
  {
    TypeParam s("A");
    ASSERT_FALSE(s.empty());
  }

  static_assert(!TypeParam("AB").empty());
}

TYPED_TEST(Inplace_string_test, comparison_operators) {
  TypeParam low("AB");
  TypeParam high("AC");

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

  static_assert(TypeParam("AB") == TypeParam("AB"));
  static_assert(TypeParam("AB") < TypeParam("AC"));
}

TYPED_TEST(Inplace_string_test, comparison_operators_prefix) {
  TypeParam shorter("A");
  TypeParam longer("AB");
  ASSERT_FALSE(shorter == longer);
  ASSERT_TRUE(shorter < longer);
  ASSERT_FALSE(longer < shorter);
}
