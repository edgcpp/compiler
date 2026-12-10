//type:cp
//options:--c++11 --gnu_version 150200:--c++11 --clang_version 230000:--ms_c++17 --microsoft_version 1950
//remark:Generated C must keep the pointee definition and pass a typed pointer.

#ifdef _MSC_VER
#define CLEAR_PADDING __builtin_zero_non_value_bits
#else  /* !defined(_MSC_VER) */
#define CLEAR_PADDING __builtin_clear_padding
#endif  /* defined(_MSC_VER) */

namespace complete_pointee {

template<typename T>
struct C {
  char a;
  T value;
};

void f(C<int>* p) {
  /* The generated C must include the definition of C<int>. */
  CLEAR_PADDING(p);
}

void g(C<int>* const p) {
  CLEAR_PADDING(p);
}

void h(C<int> (&a)[2]) {
  CLEAR_PADDING(a);
}

}  /* namespace complete_pointee */

namespace complete_array_element {

template<typename T>
struct C {
  T value;
};

template<typename T>
void f(T* p) {
  CLEAR_PADDING(p);
}

using A = C<int>[2];
template void f(A*);

/* GCC needs an explicit use of the array size to complete its type. */
static_assert(sizeof(A) == 2 * sizeof(int), "array size");

}  /* namespace complete_array_element */

#ifdef _MSC_VER
namespace accept_incomplete_pointee {

struct C;

void f(C* p) {
  __builtin_zero_non_value_bits(p);
}

}  /* namespace accept_incomplete_pointee */
#endif  /* defined(_MSC_VER) */
