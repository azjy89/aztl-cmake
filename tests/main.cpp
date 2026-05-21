#include <iostream>

#include "aztl/type_traits.hpp"

int main() {
  std::cout << "aztl test runner\n";

  static_assert(aztl::is_same_v<int, int>);
  static_assert(!aztl::is_same_v<int, double>);

  return 0;
}