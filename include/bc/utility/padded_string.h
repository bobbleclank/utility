#ifndef INCLUDE_BC_UTILITY_PADDED_STRING_H
#define INCLUDE_BC_UTILITY_PADDED_STRING_H

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdlib>
#include <format>
#include <functional>
#include <iosfwd>
#include <span>
#include <string_view>

namespace bc::utility {

template <std::size_t length, char pad, typename Tag>
  requires(length > 0)
class Padded_string {
public:
  static constexpr char pad_char = pad;

  constexpr Padded_string() { data_.fill(pad); }

  constexpr explicit Padded_string(std::string_view sv) {
    if (sv.size() > length)
      std::abort();
    const auto end = std::copy(sv.begin(), sv.end(), data_.begin());
    std::fill(end, data_.end(), pad);
  }

  constexpr std::string_view view() const {
    return std::string_view(data_.data(), size());
  }

  constexpr std::span<const char, length> bytes() const {
    return std::span<const char, length>(data_);
  }

  constexpr std::size_t size() const {
    const std::string_view all(data_.data(), data_.size());
    const auto last = all.find_last_not_of(pad);
    return last == std::string_view::npos ? 0 : last + 1;
  }

  static constexpr std::size_t max_size() { return length; }

  constexpr bool empty() const { return size() == 0; }

  friend std::strong_ordering operator<=>(const Padded_string&,
                                          const Padded_string&) = default;

  friend std::ostream& operator<<(std::ostream& os, const Padded_string& rhs) {
    return os << rhs.view();
  }

private:
  std::array<char, length> data_;
};

} // namespace bc::utility

template <std::size_t length, char pad, typename Tag>
struct std::formatter<bc::utility::Padded_string<length, pad, Tag>>
    : std::formatter<std::string_view> {
  template <typename Format_context>
  typename Format_context::iterator
  format(const bc::utility::Padded_string<length, pad, Tag>& s,
         Format_context& ctx) const {
    return std::formatter<std::string_view>::format(s.view(), ctx);
  }
};

template <std::size_t length, char pad, typename Tag>
struct std::hash<bc::utility::Padded_string<length, pad, Tag>> {
  std::size_t operator()(
      const bc::utility::Padded_string<length, pad, Tag>& s) const noexcept {
    return std::hash<std::string_view>()(s.view());
  }
};

#endif
