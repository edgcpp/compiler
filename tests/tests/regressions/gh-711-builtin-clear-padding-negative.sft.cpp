//type:fn
//options:--c++11 --gnu_version 150200:--c++11 --clang_version 230000:--ms_c++17 --microsoft_version 1950
//remark:The argument must point to a non-const object type (and complete for __builtin_clear_padding).

#ifdef _MSC_VER
#define CLEAR_PADDING __builtin_zero_non_value_bits
#else  /* !defined(_MSC_VER) */
#define CLEAR_PADDING __builtin_clear_padding
#endif  /* defined(_MSC_VER) */

namespace instantiate_pointee {

template<typename T>
struct C {
  static_assert(sizeof(T) == 0, "pointee instantiated");
};

void f(C<int>* p) {
  CLEAR_PADDING(p);
}

void g(C<char> (*p)[2]) {
  CLEAR_PADDING(p);
}

}  /* namespace instantiate_pointee */

#ifndef _MSC_VER
namespace reject_incomplete_pointee {

struct C;

void f(C* p) {
  __builtin_clear_padding(p);
}

void g(int (*p)[]) {
  __builtin_clear_padding(p);
}

}  /* namespace reject_incomplete_pointee */
#endif  /* !defined(_MSC_VER) */

namespace reject_void_pointee {

void f(void* p) {
  CLEAR_PADDING(p);
}

}  /* namespace reject_void_pointee */

namespace reject_function_pointer {

void f(void (*p)()) {
  CLEAR_PADDING(p);
}

}  /* namespace reject_function_pointer */

namespace reject_const_pointee {

void f(const int* p) {
  CLEAR_PADDING(p);
}

}  /* namespace reject_const_pointee */
