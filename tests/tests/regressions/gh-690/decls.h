// Templates whose parameters are constrained by a concept declared in an
// enclosing scope.  The same declarations appear in both translation units.
template <class T> concept C = true;

namespace m {
  template <C T> struct S;
  template <C T> using A = T;
  template <C T> constexpr bool v = true;
  template <C auto N> struct V;
  template <class T> requires C<T> struct R;
  template <template <C T> class TT> struct Z;
  template <C... Ts> struct P;
}

namespace n {
  template <class T> concept D = true;
  namespace inner {
    template <D T> struct S;
  }
}

// A concept in a sibling namespace that is first opened after the namespace
// of the template.
namespace m2 {}
namespace n2 {
  template <class T> concept E = true;
}
namespace m2 {
  template <n2::E T> struct S;
}
