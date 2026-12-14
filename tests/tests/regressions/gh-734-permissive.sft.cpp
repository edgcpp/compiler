//remark:GNU permissive static member initializer [GH #734]
//type:rp
//options:--c++14 --gnu_version 150200 --diag_warning=invalid_member_constant_type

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

int main() {
  using namespace permissive_initializer;
  return S<L>::value.i != 3 || S<C<int>>::value.i != 3 ||
         M::ordinary.i != 4 || M::dependent<L>.i != 5 ||
         M::nondependent<int>.i != 6;
}
