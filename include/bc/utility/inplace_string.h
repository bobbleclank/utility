#ifndef INCLUDE_BC_UTILITY_INPLACE_STRING_H
#define INCLUDE_BC_UTILITY_INPLACE_STRING_H

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <format>
#include <functional>
#include <iosfwd>
#include <limits>
#include <string_view>

namespace bc::utility {

template <std::size_t capacity, typename Tag>
  requires(capacity > 0 && capacity <= std::numeric_limits<std::uint8_t>::max())
class Inplace_string {
public:
  Inplace_string() = default;

  constexpr explicit Inplace_string(std::string_view sv) {
    if (sv.size() > capacity)
      std::abort();
    std::copy(sv.begin(), sv.end(), data_.begin());
    size_ = static_cast<std::uint8_t>(sv.size());
  }

  constexpr std::string_view view() const {
    return std::string_view(data_.data(), size_);
  }

  constexpr const char* begin() const { return data_.data(); }

  constexpr const char* end() const {
    // NOLINTNEXTLINE(*-pro-bounds-pointer-arithmetic): size_ <= capacity
    return data_.data() + size_;
  }

  constexpr const char& front() const {
    if (size_ == 0)
      std::abort();
    return data_.front();
  }

  constexpr const char& back() const {
    if (size_ == 0)
      std::abort();
    // NOLINTBEGIN(*-pro-bounds-avoid-unchecked-container-access)
    // NOLINTNEXTLINE(*-pro-bounds-constant-array-index): 0 < size_ <= capacity
    return data_[size_ - 1];
    // NOLINTEND(*-pro-bounds-avoid-unchecked-container-access)
  }

  constexpr std::size_t size() const { return std::size_t{size_}; }

  static constexpr std::size_t max_size() { return capacity; }

  constexpr bool empty() const { return size_ == 0; }

  constexpr void push_back(char c) {
    if (size_ == capacity)
      std::abort();
    // NOLINTBEGIN(*-pro-bounds-avoid-unchecked-container-access)
    // NOLINTNEXTLINE(*-pro-bounds-constant-array-index): size_ < capacity
    data_[size_] = c;
    // NOLINTEND(*-pro-bounds-avoid-unchecked-container-access)
    ++size_;
  }

  constexpr void pop_back() {
    if (size_ == 0)
      std::abort();
    --size_;
  }

  friend constexpr bool operator==(const Inplace_string& lhs,
                                   const Inplace_string& rhs) {
    return lhs.view() == rhs.view();
  }

  friend constexpr std::strong_ordering operator<=>(const Inplace_string& lhs,
                                                    const Inplace_string& rhs) {
    return lhs.view() <=> rhs.view();
  }

  friend std::ostream& operator<<(std::ostream& os, const Inplace_string& rhs) {
    return os << rhs.view();
  }

private:
  std::array<char, capacity> data_ = {};
  std::uint8_t size_ = 0;
};

} // namespace bc::utility

template <std::size_t capacity, typename Tag>
struct std::formatter<bc::utility::Inplace_string<capacity, Tag>>
    : std::formatter<std::string_view> {
  template <typename Format_context>
  typename Format_context::iterator
  format(const bc::utility::Inplace_string<capacity, Tag>& s,
         Format_context& ctx) const {
    return std::formatter<std::string_view>::format(s.view(), ctx);
  }
};

template <std::size_t capacity, typename Tag>
struct std::hash<bc::utility::Inplace_string<capacity, Tag>> {
  std::size_t operator()(
      const bc::utility::Inplace_string<capacity, Tag>& s) const noexcept {
    return std::hash<std::string_view>()(s.view());
  }
};

#endif
