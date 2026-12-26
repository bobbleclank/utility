#ifndef TEST_OPERATOR_CONCEPTS_H
#define TEST_OPERATOR_CONCEPTS_H

namespace bc::utility::test {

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

} // namespace bc::utility::test

#endif
