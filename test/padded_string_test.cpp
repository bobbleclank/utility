#include "bc/utility/padded_string.h"

#include <cstddef>
#include <string>

#include <gtest/gtest.h>

using namespace bc::utility;

namespace {

struct Tag {};

template <typename T>
class Padded_string_test : public testing::Test {};

using Padded_string_types =
    testing::Types<Padded_string<4, ' ', Tag>, Padded_string<4, '\0', Tag>,
                   Padded_string<20, ' ', Tag>, Padded_string<20, '\0', Tag>>;

TYPED_TEST_SUITE(Padded_string_test, Padded_string_types);

template <typename T>
using Padded_string_DeathTest = Padded_string_test<T>;

TYPED_TEST_SUITE(Padded_string_DeathTest, Padded_string_types);

template <std::size_t length>
concept Valid_padded_string =
    requires { typename Padded_string<length, ' ', Tag>; };

} // namespace

TEST(Padded_string, length_constraint) {
  static_assert(Valid_padded_string<1>);
  static_assert(Valid_padded_string<4>);
  static_assert(Valid_padded_string<20>);

  static_assert(!Valid_padded_string<0>);
}

TEST(Padded_string, pad_char) {
  using String4 = Padded_string<4, ' ', Tag>;
  static_assert(String4::pad_char == ' ');

  using String20 = Padded_string<20, '\0', Tag>;
  static_assert(String20::pad_char == '\0');
}

TYPED_TEST(Padded_string_test, default_constructor) {
  TypeParam s;
  ASSERT_EQ(s.view(), "");

  static_assert(TypeParam().view() == "");
}

TYPED_TEST(Padded_string_test, string_view_constructor) {
  constexpr auto pad_char = TypeParam::pad_char;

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
    auto str = std::string("A") + pad_char + 'B';
    TypeParam s(str);
    ASSERT_EQ(s.view(), str);
  }
  {
    auto str = pad_char + std::string("AB");
    TypeParam s(str);
    ASSERT_EQ(s.view(), str);
  }
  {
    auto str = std::string("AB") + pad_char;
    TypeParam s(str);
    ASSERT_EQ(s.view(), "AB");
  }

  static_assert(TypeParam("AB").view() == "AB");
}

TYPED_TEST(Padded_string_DeathTest, string_view_constructor) {
  std::string str(TypeParam::max_size() + 1, 'A');
  ASSERT_DEATH(TypeParam s(str), "");
}

TYPED_TEST(Padded_string_test, size) {
  constexpr auto pad_char = TypeParam::pad_char;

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
  {
    auto str = std::string("A") + pad_char + 'B';
    TypeParam s(str);
    ASSERT_EQ(s.size(), std::size_t{3});
  }
  {
    auto str = pad_char + std::string("AB");
    TypeParam s(str);
    ASSERT_EQ(s.size(), std::size_t{3});
  }
  {
    auto str = std::string("AB") + pad_char;
    TypeParam s(str);
    ASSERT_EQ(s.size(), std::size_t{2});
  }

  static_assert(TypeParam("AB").size() == std::size_t{2});
}

TEST(Padded_string, max_size) {
  using String4 = Padded_string<4, ' ', Tag>;
  static_assert(String4::max_size() == 4);

  using String20 = Padded_string<20, '\0', Tag>;
  static_assert(String20::max_size() == 20);
}

TYPED_TEST(Padded_string_test, empty) {
  constexpr auto pad_char = TypeParam::pad_char;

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
  {
    auto str = pad_char + std::string("A");
    TypeParam s(str);
    ASSERT_FALSE(s.empty());
  }
  {
    auto str = std::string("A") + pad_char;
    TypeParam s(str);
    ASSERT_FALSE(s.empty());
  }
  {
    std::string str(1, pad_char);
    TypeParam s(str);
    ASSERT_TRUE(s.empty());
  }

  static_assert(!TypeParam("AB").empty());
}

TYPED_TEST(Padded_string_test, comparison_operators) {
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

TYPED_TEST(Padded_string_test, comparison_operators_padding) {
  {
    TypeParam shorter("A");
    TypeParam longer("AB");
    ASSERT_FALSE(shorter == longer);
    ASSERT_TRUE(shorter < longer);
    ASSERT_FALSE(shorter > longer);
  }
  {
    TypeParam s("AB");
    TypeParam padded(std::string("AB") + TypeParam::pad_char);
    ASSERT_TRUE(s == padded);
    ASSERT_FALSE(s < padded);
    ASSERT_FALSE(s > padded);
  }
}

TEST(Padded_string, comparison_operators_high_pad) {
  using String4 = Padded_string<4, '~', Tag>;

  String4 shorter("A");
  String4 longer("AB");
  ASSERT_FALSE(shorter == longer);
  ASSERT_FALSE(shorter < longer);
  ASSERT_TRUE(shorter > longer);
}
