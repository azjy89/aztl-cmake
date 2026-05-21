#pragma once

namespace aztl {

// ============================================================
// integral_constant
// ============================================================

template <typename T, T Value> struct integral_constant {
  static constexpr T value = Value;

  using value_type = T;
  using type = integral_constant<T, Value>;

  constexpr operator value_type() const noexcept { return value; }

  constexpr value_type operator()() const noexcept { return value; }
};

using true_type = integral_constant<bool, true>;
using false_type = integral_constant<bool, false>;

// ============================================================
// remove_* traits
// Put these early because many other traits depend on them.
// ============================================================

template <typename T> struct remove_reference {
  using type = T;
};

template <typename T> struct remove_reference<T &> {
  using type = T;
};

template <typename T> struct remove_reference<T &&> {
  using type = T;
};

template <typename T>
using remove_reference_t = typename remove_reference<T>::type;

template <typename T> struct remove_const {
  using type = T;
};

template <typename T> struct remove_const<const T> {
  using type = T;
};

template <typename T> using remove_const_t = typename remove_const<T>::type;

template <typename T> struct remove_volatile {
  using type = T;
};

template <typename T> struct remove_volatile<volatile T> {
  using type = T;
};

template <typename T>
using remove_volatile_t = typename remove_volatile<T>::type;

template <typename T> struct remove_cv {
  using type = remove_const_t<remove_volatile_t<T>>;
};

template <typename T> using remove_cv_t = typename remove_cv<T>::type;

template <typename T> struct remove_pointer {
  using type = T;
};

template <typename T> struct remove_pointer<T *> {
  using type = T;
};

template <typename T> struct remove_pointer<T *const> {
  using type = T;
};

template <typename T> struct remove_pointer<T *volatile> {
  using type = T;
};

template <typename T> struct remove_pointer<T *const volatile> {
  using type = T;
};

template <typename T> using remove_pointer_t = typename remove_pointer<T>::type;

template <typename T> struct remove_extent {
  using type = T;
};

template <typename T> struct remove_extent<T[]> {
  using type = T;
};

template <typename T, unsigned long N> struct remove_extent<T[N]> {
  using type = T;
};

template <typename T> using remove_extent_t = typename remove_extent<T>::type;

// ============================================================
// add_* traits
// Put these before decay because decay uses add_pointer_t.
// ============================================================

template <typename T> struct add_pointer {
  using type = remove_reference_t<T> *;
};

template <typename T> using add_pointer_t = typename add_pointer<T>::type;

template <typename T> struct add_lvalue_reference {
  using type = T &;
};

template <> struct add_lvalue_reference<void> {
  using type = void;
};

template <> struct add_lvalue_reference<const void> {
  using type = const void;
};

template <> struct add_lvalue_reference<volatile void> {
  using type = volatile void;
};

template <> struct add_lvalue_reference<const volatile void> {
  using type = const volatile void;
};

template <typename T>
using add_lvalue_reference_t = typename add_lvalue_reference<T>::type;

template <typename T> struct add_rvalue_reference {
  using type = T &&;
};

template <> struct add_rvalue_reference<void> {
  using type = void;
};

template <> struct add_rvalue_reference<const void> {
  using type = const void;
};

template <> struct add_rvalue_reference<volatile void> {
  using type = volatile void;
};

template <> struct add_rvalue_reference<const volatile void> {
  using type = const volatile void;
};

template <typename T>
using add_rvalue_reference_t = typename add_rvalue_reference<T>::type;

// ============================================================
// SFINAE / type selection
// ============================================================

template <bool Condition, typename T = void> struct enable_if {};

template <typename T> struct enable_if<true, T> {
  using type = T;
};

template <bool Condition, typename T = void>
using enable_if_t = typename enable_if<Condition, T>::type;

template <bool Condition, typename TrueType, typename FalseType>
struct conditional {
  using type = TrueType;
};

template <typename TrueType, typename FalseType>
struct conditional<false, TrueType, FalseType> {
  using type = FalseType;
};

template <bool Condition, typename TrueType, typename FalseType>
using conditional_t =
    typename conditional<Condition, TrueType, FalseType>::type;

// ============================================================
// is_* traits
// ============================================================

template <typename T, typename U> struct is_same : false_type {};

template <typename T> struct is_same<T, T> : true_type {};

template <typename T, typename U>
inline constexpr bool is_same_v = is_same<T, U>::value;

template <typename T> struct is_lvalue_reference : false_type {};

template <typename T> struct is_lvalue_reference<T &> : true_type {};

template <typename T>
inline constexpr bool is_lvalue_reference_v = is_lvalue_reference<T>::value;

template <typename T> struct is_rvalue_reference : false_type {};

template <typename T> struct is_rvalue_reference<T &&> : true_type {};

template <typename T>
inline constexpr bool is_rvalue_reference_v = is_rvalue_reference<T>::value;

template <typename T> struct is_const : false_type {};

template <typename T> struct is_const<const T> : true_type {};

template <typename T> inline constexpr bool is_const_v = is_const<T>::value;

// ============================================================
// is_void
// ============================================================

template <typename T> struct is_void_impl : false_type {};

template <> struct is_void_impl<void> : true_type {};

template <typename T> struct is_void : is_void_impl<remove_cv_t<T>> {};

template <typename T> inline constexpr bool is_void_v = is_void<T>::value;

// ============================================================
// is_integral
// ============================================================

template <typename T> struct is_integral_impl : false_type {};

template <> struct is_integral_impl<bool> : true_type {};

template <> struct is_integral_impl<char> : true_type {};

template <> struct is_integral_impl<signed char> : true_type {};

template <> struct is_integral_impl<unsigned char> : true_type {};

template <> struct is_integral_impl<wchar_t> : true_type {};

template <> struct is_integral_impl<char16_t> : true_type {};

template <> struct is_integral_impl<char32_t> : true_type {};

template <> struct is_integral_impl<short> : true_type {};

template <> struct is_integral_impl<unsigned short> : true_type {};

template <> struct is_integral_impl<int> : true_type {};

template <> struct is_integral_impl<unsigned int> : true_type {};

template <> struct is_integral_impl<long> : true_type {};

template <> struct is_integral_impl<unsigned long> : true_type {};

template <> struct is_integral_impl<long long> : true_type {};

template <> struct is_integral_impl<unsigned long long> : true_type {};

template <typename T> struct is_integral : is_integral_impl<remove_cv_t<T>> {};

template <typename T>
inline constexpr bool is_integral_v = is_integral<T>::value;

// ============================================================
// is_floating_point
// ============================================================

template <typename T> struct is_floating_point_impl : false_type {};

template <> struct is_floating_point_impl<float> : true_type {};

template <> struct is_floating_point_impl<double> : true_type {};

template <> struct is_floating_point_impl<long double> : true_type {};

template <typename T>
struct is_floating_point : is_floating_point_impl<remove_cv_t<T>> {};

template <typename T>
inline constexpr bool is_floating_point_v = is_floating_point<T>::value;

// ============================================================
// is_arithmetic
// ============================================================

template <typename T>
struct is_arithmetic
    : integral_constant<bool, is_integral_v<T> || is_floating_point_v<T>> {};

template <typename T>
inline constexpr bool is_arithmetic_v = is_arithmetic<T>::value;

// ============================================================
// is_pointer
// ============================================================

template <typename T> struct is_pointer_impl : false_type {};

template <typename T> struct is_pointer_impl<T *> : true_type {};

template <typename T> struct is_pointer : is_pointer_impl<remove_cv_t<T>> {};

template <typename T> inline constexpr bool is_pointer_v = is_pointer<T>::value;

// ============================================================
// is_array
// ============================================================

template <typename T> struct is_array : false_type {};

template <typename T> struct is_array<T[]> : true_type {};

template <typename T, unsigned long N> struct is_array<T[N]> : true_type {};

template <typename T> inline constexpr bool is_array_v = is_array<T>::value;

// ============================================================
// decay
// ============================================================

template <typename T> struct decay {
private:
  using U = remove_reference_t<T>;

public:
  using type = conditional_t<is_array_v<U>, add_pointer_t<remove_extent_t<U>>,
                             remove_cv_t<U>>;
};

template <typename T> using decay_t = typename decay<T>::type;

} // namespace aztl