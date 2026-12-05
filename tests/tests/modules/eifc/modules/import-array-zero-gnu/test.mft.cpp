//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --gnu_version=150100 --modules

import foo;

/* A zero-length array is a complete type, distinct from an array whose bound
   is unspecified. */
template <typename T> struct Bound;
template <typename T> struct Bound<T[]> { static const int value = 1; };
template <typename T> struct Bound<T[0]> { static const int value = 2; };

static_assert(sizeof(zero) == 0);
static_assert(Bound<decltype(zero)>::value == 2);

int main() {
  return 0;
}
