//type:fp
//options:--c++17 --gnu_version 150200
//remark:Braced casts to references to GNU vector and complex types
//
// In generated C++, a braced functional-notation cast to a reference to
// const of a GNU vector or complex type, like R{1, 2, 3, 4} with
// "using R = const V&", and a braced initializer for such a reference, caused
// an internal error.  One to an rvalue reference to such a type, like
// RR{1, 2, 3, 4} with "using RR = V&&", got an extra pair of braces
// ("RR{{1, 2, 3, 4}}"), which g++ rejects.

using V = int __attribute__((vector_size(16)));
using RV = const V&;
using RRV = V&&;
using C = _Complex double;
using RC = const C&;
using RRC = C&&;
template<class T> int size(T&&) { return sizeof(T); }
template<class T, class U> struct same { static const bool value = false; };
template<class T> struct same<T, T> { static const bool value = true; };
template<class T> constexpr bool is_lvalue(T&&) { return same<T, T&>::value; }
int i;

RV v1 = RV{1, 2, 3, 4};
const V &v2{1, 2, 3, 4};
auto &&v3 = RV{1, 2, 3, 4};
auto &&v4 = RRV{1, 2, 3, 4};
V &&v5{1, 2, 3, 4};
RC c1 = RC{1.0, 2.0};
const C &c2{1.0, 2.0};
auto &&c3 = RRC{1.0, 2.0};
static_assert(same<decltype((RV{1, 2, 3, 4})), RV>::value, "");
static_assert(same<decltype((RRV{1, 2, 3, 4})), RRV>::value, "");
static_assert(same<decltype((RRC{1.0, 2.0})), RRC>::value, "");
static_assert(is_lvalue(RV{1, 2, 3, 4}) && !is_lvalue(RRV{1, 2, 3, 4}), "");
int f() {
  auto &&a = RV{i, 2, 3, 4};
  const V &b{1, i, 3, 4};
  RC c = RC{1.0, 2.0};
  auto &&d = RRV{1, 2, i, 4};
  V &&e{1, 2, 3, i};
  RRC g = RRC{1.0, 2.0};
  return a[0] + b[1] + (int)__real__ c + d[2] + e[3] + (int)__imag__ g +
         size(RV{1, 2, 3, i}) + size(RRV{i, 2, 3, 4});
}
template<class T> int g(T x) {
  using TV = T __attribute__((vector_size(16)));
  using TR = const TV&;
  using TRR = TV&&;
  auto &&a = TR{x, x, x, x};
  auto &&b = TRR{x, x, x, x};
  return a[0] + b[1];
}
int n = g(1);
