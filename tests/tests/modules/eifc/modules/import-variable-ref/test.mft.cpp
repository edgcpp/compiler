//type:cp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

template <typename T> constexpr bool is_lvalue_reference_v = false;
template <typename T> constexpr bool is_lvalue_reference_v<T &> = true;
template <typename T> constexpr bool is_rvalue_reference_v = false;
template <typename T> constexpr bool is_rvalue_reference_v<T &&> = true;

/* The reference kind of an exported reference variable survives the module
   interface file. */
static_assert(is_lvalue_reference_v<decltype(lref)>, "");
static_assert(!is_rvalue_reference_v<decltype(lref)>, "");
static_assert(is_rvalue_reference_v<decltype(rref)>, "");
static_assert(!is_lvalue_reference_v<decltype(rref)>, "");

int main() {
  return 0;
}
