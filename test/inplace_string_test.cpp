#include "bc/utility/inplace_string.h"

#include "operator_concepts.h"

#include <cstddef>
#include <format>
#include <functional>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_set>

#include <gtest/gtest.h>

using namespace bc::utility;
using namespace bc::utility::test;
using namespace std::string_view_literals;

namespace {

struct Tag {};
struct Other_tag {};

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

TYPED_TEST(Inplace_string_test, conversions) {
  constexpr auto max_size = TypeParam::max_size();
  using Other = Inplace_string<max_size, Other_tag>;
  using Other_capacity = Inplace_string<max_size + 1, Tag>;

  static_assert(std::is_constructible_v<TypeParam, std::string_view>);
  static_assert(!std::is_convertible_v<std::string_view, TypeParam>);
  static_assert(!std::is_convertible_v<TypeParam, std::string_view>);
  static_assert(!std::is_constructible_v<std::string, TypeParam>);
  static_assert(!std::is_constructible_v<TypeParam, Other>);
  static_assert(!std::is_constructible_v<TypeParam, Other_capacity>);
  static_assert(!std::is_constructible_v<Other_capacity, TypeParam>);
}

TYPED_TEST(Inplace_string_test, begin) {
  {
    TypeParam s;
    ASSERT_EQ(s.begin(), s.end());
  }
  {
    TypeParam s("AB");
    ASSERT_EQ(*s.begin(), 'A');
  }

  static_assert(*TypeParam("AB").begin() == 'A');
}

TYPED_TEST(Inplace_string_test, end) {
  {
    TypeParam s;
    ASSERT_EQ(std::string_view(s.begin(), s.end()), "");
  }
  {
    TypeParam s("AB");
    ASSERT_EQ(std::string_view(s.begin(), s.end()), "AB");
  }
  {
    std::string str(TypeParam::max_size(), 'A');
    TypeParam s(str);
    ASSERT_EQ(std::string_view(s.begin(), s.end()), str);
  }
  {
    TypeParam s("ABC");
    s.pop_back();
    ASSERT_EQ(std::string_view(s.begin(), s.end()), "AB");
  }

  static_assert([] {
    TypeParam s("AB");
    return s.end() - s.begin();
  }() == std::ptrdiff_t{2});
}

TYPED_TEST(Inplace_string_test, front) {
  {
    TypeParam s("A");
    ASSERT_EQ(s.front(), 'A');
  }
  {
    TypeParam s("AB");
    ASSERT_EQ(s.front(), 'A');
  }

  static_assert(TypeParam("AB").front() == 'A');
}

TYPED_TEST(Inplace_string_DeathTest, front) {
  TypeParam s;
  ASSERT_DEATH(s.front(), "");
}

TYPED_TEST(Inplace_string_test, back) {
  {
    TypeParam s("A");
    ASSERT_EQ(s.back(), 'A');
  }
  {
    TypeParam s("AB");
    ASSERT_EQ(s.back(), 'B');
  }
  {
    std::string str(TypeParam::max_size() - 1, 'A');
    TypeParam s(str + 'Z');
    ASSERT_EQ(s.back(), 'Z');
  }
  {
    TypeParam s("ABC");
    s.pop_back();
    ASSERT_EQ(s.back(), 'B');
  }

  static_assert(TypeParam("AB").back() == 'B');
}

TYPED_TEST(Inplace_string_DeathTest, back) {
  TypeParam s;
  ASSERT_DEATH(s.back(), "");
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

TYPED_TEST(Inplace_string_test, push_back) {
  {
    TypeParam s;
    s.push_back('A');
    ASSERT_EQ(s.view(), "A");
  }
  {
    TypeParam s("AB");
    s.push_back('C');
    ASSERT_EQ(s.view(), "ABC");
  }
  {
    std::string str(TypeParam::max_size() - 1, 'A');
    TypeParam s(str);
    s.push_back('Z');
    ASSERT_EQ(s.view(), str + 'Z');
  }

  static_assert([] {
    TypeParam s("A");
    s.push_back('B');
    return s.view().back();
  }() == 'B');
}

TYPED_TEST(Inplace_string_DeathTest, push_back) {
  std::string str(TypeParam::max_size(), 'A');
  TypeParam s(str);
  ASSERT_DEATH(s.push_back('Z'), "");
}

TYPED_TEST(Inplace_string_test, pop_back) {
  {
    TypeParam s("A");
    s.pop_back();
    ASSERT_EQ(s.view(), "");
  }
  {
    TypeParam s("AB");
    s.pop_back();
    ASSERT_EQ(s.view(), "A");
  }
  {
    std::string str(TypeParam::max_size() - 1, 'A');
    TypeParam s(str + 'Z');
    s.pop_back();
    ASSERT_EQ(s.view(), str);
  }
  {
    TypeParam s("AB");
    s.pop_back();
    s.push_back('C');
    ASSERT_EQ(s.view(), "AC");
  }

  static_assert([] {
    TypeParam s("AB");
    s.pop_back();
    return s.view().back();
  }() == 'A');
}

TYPED_TEST(Inplace_string_DeathTest, pop_back) {
  TypeParam s;
  ASSERT_DEATH(s.pop_back(), "");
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

TYPED_TEST(Inplace_string_test, comparison_operators_stale) {
  TypeParam popped("ABC");
  popped.pop_back();

  TypeParam same_view("AB");
  ASSERT_TRUE(popped == same_view);
  ASSERT_FALSE(popped < same_view);
  ASSERT_FALSE(same_view < popped);

  TypeParam same_bytes("ABC");
  ASSERT_FALSE(popped == same_bytes);
  ASSERT_TRUE(popped < same_bytes);
  ASSERT_FALSE(same_bytes < popped);
}

TYPED_TEST(Inplace_string_test, operand_types) {
  constexpr auto max_size = TypeParam::max_size();
  using Other = Inplace_string<max_size, Other_tag>;
  using Other_capacity = Inplace_string<max_size + 1, Tag>;

  static_assert(Equality_operator<TypeParam, TypeParam>);
  static_assert(!Equality_operator<TypeParam, std::string_view>);
  static_assert(!Equality_operator<std::string_view, TypeParam>);
  static_assert(!Equality_operator<TypeParam, const char*>);
  static_assert(!Equality_operator<const char*, TypeParam>);
  static_assert(!Equality_operator<TypeParam, Other>);
  static_assert(!Equality_operator<TypeParam, Other_capacity>);

  static_assert(Three_way_comparison_operator<TypeParam, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, std::string_view>);
  static_assert(!Three_way_comparison_operator<std::string_view, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, const char*>);
  static_assert(!Three_way_comparison_operator<const char*, TypeParam>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other>);
  static_assert(!Three_way_comparison_operator<TypeParam, Other_capacity>);
}

TYPED_TEST(Inplace_string_test, stream_insertion_operator) {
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
    TypeParam s("ABC");
    s.pop_back();
    std::ostringstream oss;
    oss << s;
    ASSERT_EQ(oss.str(), "AB");
  }
  {
    std::ostringstream oss;
    oss << TypeParam("A\0B\0"sv);
    ASSERT_EQ(oss.str(), "A\0B\0"sv);
  }
  {
    std::ostringstream oss;
    oss << std::setw(4) << TypeParam("AB");
    ASSERT_EQ(oss.str(), "  AB");
  }
}

TYPED_TEST(Inplace_string_test, formatter) {
  ASSERT_EQ(std::format("{}", TypeParam()), "");
  ASSERT_EQ(std::format("{}", TypeParam("AB")), "AB");
  {
    TypeParam s("ABC");
    s.pop_back();
    ASSERT_EQ(std::format("{}", s), "AB");
  }
  ASSERT_EQ(std::format("{}", TypeParam("A\0B\0"sv)), "A\0B\0"sv);
  ASSERT_EQ(std::format("{:4}", TypeParam("AB")), "AB  ");
}

TYPED_TEST(Inplace_string_test, hash) {
  {
    ASSERT_EQ(std::hash<TypeParam>()(TypeParam("AB")),
              std::hash<std::string_view>()("AB"));
  }
  {
    TypeParam s("ABC");
    s.pop_back();
    ASSERT_EQ(std::hash<TypeParam>()(s), std::hash<std::string_view>()("AB"));
  }
  {
    std::unordered_set<TypeParam> s;
    s.insert(TypeParam("AB"));
    ASSERT_NE(s.find(TypeParam("AB")), s.end());
    ASSERT_EQ(s.find(TypeParam("AC")), s.end());
  }
}
