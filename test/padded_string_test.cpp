#include "bc/utility/padded_string.h"

#include "operator_concepts.h"

#include <cstddef>
#include <format>
#include <functional>
#include <iomanip>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_set>

#include <gtest/gtest.h>

using namespace bc::utility;
using namespace bc::utility::test;

namespace {

struct Tag {};
struct Other_tag {};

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

TYPED_TEST(Padded_string_test, conversions) {
  constexpr auto max_size = TypeParam::max_size();
  constexpr auto pad_char = TypeParam::pad_char;
  using Other = Padded_string<max_size, pad_char, Other_tag>;
  using Other_length = Padded_string<max_size + 1, pad_char, Tag>;
  using Other_pad = Padded_string<max_size, '~', Tag>;

  static_assert(std::is_constructible_v<TypeParam, std::string_view>);
  static_assert(!std::is_convertible_v<std::string_view, TypeParam>);
  static_assert(!std::is_convertible_v<TypeParam, std::string_view>);
  static_assert(!std::is_constructible_v<std::string, TypeParam>);
  static_assert(!std::is_constructible_v<TypeParam, Other>);
  static_assert(!std::is_constructible_v<TypeParam, Other_length>);
  static_assert(!std::is_constructible_v<Other_length, TypeParam>);
  static_assert(!std::is_constructible_v<TypeParam, Other_pad>);
  static_assert(!std::is_constructible_v<Other_pad, TypeParam>);
}

TYPED_TEST(Padded_string_test, bytes) {
  constexpr auto max_size = TypeParam::max_size();
  constexpr auto pad_char = TypeParam::pad_char;

  {
    TypeParam s;
    std::string expected(max_size, pad_char);
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }
  {
    TypeParam s("");
    std::string expected(max_size, pad_char);
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }
  {
    TypeParam s("AB");
    auto expected = std::string("AB") + std::string(max_size - 2, pad_char);
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }
  {
    std::string str(max_size, 'A');
    TypeParam s(str);
    auto expected = str;
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }
  {
    auto str = std::string("A") + pad_char + 'B';
    TypeParam s(str);
    auto expected = str + std::string(max_size - 3, pad_char);
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }
  {
    auto str = pad_char + std::string("AB");
    TypeParam s(str);
    auto expected = str + std::string(max_size - 3, pad_char);
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }
  {
    auto str = std::string("AB") + pad_char;
    TypeParam s(str);
    auto expected = std::string("AB") + std::string(max_size - 2, pad_char);
    ASSERT_EQ(std::string_view(s.bytes()), expected);
  }

  using Bytes = std::span<const char, max_size>;
  static_assert(std::is_same_v<decltype(TypeParam().bytes()), Bytes>);

  static_assert(TypeParam("A").bytes().front() == 'A');
  static_assert(TypeParam("A").bytes().back() == pad_char);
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

TYPED_TEST(Padded_string_test, operand_types) {
  constexpr auto max_size = TypeParam::max_size();
  constexpr auto pad_char = TypeParam::pad_char;
  using Other = Padded_string<max_size, pad_char, Other_tag>;
  using Other_length = Padded_string<max_size + 1, pad_char, Tag>;
  using Other_pad = Padded_string<max_size, '~', Tag>;

  static_assert(Equality_operator<TypeParam, TypeParam>);
  static_assert(!Equality_operator<TypeParam, std::string_view>);
  static_assert(!Equality_operator<std::string_view, TypeParam>);
  static_assert(!Equality_operator<TypeParam, const char*>);
  static_assert(!Equality_operator<const char*, TypeParam>);
  static_assert(!Equality_operator<TypeParam, Other>);
  static_assert(!Equality_operator<TypeParam, Other_length>);
  static_assert(!Equality_operator<TypeParam, Other_pad>);

  static_assert(Three_way_comparison_operator<TypeParam, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, std::string_view>);
  static_assert(!Three_way_comparison_operator<std::string_view, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, const char*>);
  static_assert(!Three_way_comparison_operator<const char*, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other_length>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other_pad>);
}

TYPED_TEST(Padded_string_test, stream_insertion_operator) {
  {
    std::ostringstream oss;
    oss << TypeParam();
    ASSERT_EQ(oss.str(), "");
  }
  {
    std::ostringstream oss;
    oss << TypeParam("AB");
    ASSERT_EQ(oss.str(), "AB");
  }
  {
    std::ostringstream oss;
    oss << TypeParam(std::string("AB") + TypeParam::pad_char);
    ASSERT_EQ(oss.str(), "AB");
  }
  {
    std::ostringstream oss;
    oss << std::setw(4) << TypeParam("AB");
    ASSERT_EQ(oss.str(), "  AB");
  }
}

TYPED_TEST(Padded_string_test, formatter) {
  ASSERT_EQ(std::format("{}", TypeParam()), "");
  ASSERT_EQ(std::format("{}", TypeParam("AB")), "AB");
  ASSERT_EQ(
      std::format("{}", TypeParam(std::string("AB") + TypeParam::pad_char)),
      "AB");
  ASSERT_EQ(std::format("{:4}", TypeParam("AB")), "AB  ");
}

TYPED_TEST(Padded_string_test, hash) {
  {
    ASSERT_EQ(std::hash<TypeParam>()(TypeParam("AB")),
              std::hash<std::string_view>()("AB"));
  }
  {
    std::unordered_set<TypeParam> s;
    s.insert(TypeParam("AB"));
    ASSERT_NE(s.find(TypeParam("AB")), s.end());
    ASSERT_EQ(s.find(TypeParam("AC")), s.end());
  }
}
