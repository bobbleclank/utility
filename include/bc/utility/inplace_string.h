#ifndef INCLUDE_BC_UTILITY_INPLACE_STRING_H
#define INCLUDE_BC_UTILITY_INPLACE_STRING_H

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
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

  constexpr std::size_t size() const { return std::size_t{size_}; }

  static constexpr std::size_t max_size() { return capacity; }

  constexpr bool empty() const { return size_ == 0; }

  friend constexpr bool operator==(const Inplace_string& lhs,
                                   const Inplace_string& rhs) {
    return lhs.view() == rhs.view();
  }

  friend constexpr std::strong_ordering operator<=>(const Inplace_string& lhs,
                                                    const Inplace_string& rhs) {
    return lhs.view() <=> rhs.view();
  }

private:
  std::array<char, capacity> data_ = {};
  std::uint8_t size_ = 0;
};

} // namespace bc::utility

#endif
