#pragma once

#include "type_traits.hpp"

namespace aztl {
template <typename T> constexpr remove_reference_t<T> &&move(T &&t) noexcept {
  return static_cast<remove_reference_t<T> &&>(t);
}

// ============================================================
// forward
// ============================================================
//
// forward is used for perfect forwarding.
// It preserves whether the original argument was an lvalue or rvalue.
//
// There are two overloads:
//   1. one for forwarding lvalues
//   2. one for forwarding rvalues

template <typename T> constexpr T &&forward(remove_reference_t<T> &t) noexcept {
  return static_cast<T &&>(t);
}

template <typename T>
constexpr T &&forward(remove_reference_t<T> &&t) noexcept {
  static_assert(!is_lvalue_reference_v<T>,
                "aztl::forward<T>(rvalue) cannot forward as lvalue reference");
  return static_cast<T &&>(t);
}

template <typename T> constexpr void swap(T &a, T &b) noexcept {
  T temp = move(a);
  a = move(b);
  b = move(temp);
}

template <typename T, typename U = T>
constexpr T exchange(T &obj, U &&new_value) {
  T old_value = move(obj);
  obj = forward<U>(new_value);
  return old_value;
}
} // namespace aztl