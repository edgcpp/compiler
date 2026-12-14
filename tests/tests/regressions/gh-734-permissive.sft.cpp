//remark:GNU permissive static member initializer [GH #734]
//type:rp
//options:--c++14 --gnu_version 150200 --diag_warning=invalid_member_constant_type

extern "C" int printf(const char *, ...);

namespace permissive_initializer {
  struct L {
    int i;
    constexpr L(int n) : i(n) {}
  };

  template<typename T> struct S {
    static const T value = 3;
  };
  template<typename T> const T S<T>::value;

  template<typename T> struct C {
    T i;
    constexpr C(int n) : i(n) {}
  };
  S<C<int>> s;

  struct M {
    static const L ordinary = 4;
    template<typename T> static const T dependent = 5;
    template<typename> static const L nondependent = 6;
  };
  const L M::ordinary;
  template<typename T> const T M::dependent;
  template<typename T> const L M::nondependent;
}

namespace permissive_dynamic_initializer {
  struct L {
    int i;
    constexpr L(int n) : i(n) {}
  };

  int f() { return 7; }

  template<typename T> struct S {
    static const T value = f();
  };
  template<typename T> const T S<T>::value;

  S<L> s;
}

int failures = 0;
void check(const char *name, int actual, int expected) {
  if (actual != expected) {
    ++failures;
    printf("FAILED: %s: %d instead of %d\n", name, actual, expected);
  }
}

int main() {
  using namespace permissive_initializer;
  namespace pdi = permissive_dynamic_initializer;
  check("S<L>::value", S<L>::value.i, 3);
  check("S<C<int>>::value", S<C<int>>::value.i, 3);
  check("M::ordinary", M::ordinary.i, 4);
  check("M::dependent<L>", M::dependent<L>.i, 5);
  check("M::nondependent<int>", M::nondependent<int>.i, 6);
  check("pdi::S<pdi::L>::value", pdi::S<pdi::L>::value.i, 7);
  return failures;
}
