//type:fp
//options:--c++20 --disable-expensive-check=base_path_consistency:--c++20 --gnu_version 150200 --disable-expensive-check=base_path_consistency:--c++20 --clang_version 230100 --disable-expensive-check=base_path_consistency:--ms_c++20 --microsoft_version 1952 --disable-expensive-check=base_path_consistency
// Member lookup in base classes visits only the direct base classes of each
// class and reaches indirect base classes by recursion.  Check that the
// results of such lookups are unchanged for deep hierarchies, shared and
// direct virtual base classes, and dominance.

template<typename T, typename U>
constexpr bool is_same = false;
template<typename T>
constexpr bool is_same<T, T> = true;

namespace deep_chain
{
  struct B0 { int m; static constexpr int depth = 0; };
  struct B1 : B0 {};
  struct B2 : B1 {};
  struct B3 : B2 {};
  struct B4 : B3 {};
  struct B5 : B4 {};
  struct B6 : B5 { static constexpr int depth = 6; };
  struct B7 : B6 {};
  struct B8 : B7 {};

  static_assert(is_same<decltype(&B8::m), int B0::*>);
  static_assert(B8::depth == 6);
  static_assert(B5::depth == 0);
}

namespace shared_virtual_base
{
  struct V { int v; };
  struct A : virtual V {};
  struct B : virtual V {};
  struct C : A, B {};
  // V is both a direct and an indirect base class of D.
  struct D : C, virtual V {};

  int f(D &d) { return d.v; }
  static_assert(is_same<decltype(&D::v), int V::*>);
}

namespace direct_virtual_base_with_indirect_preferred_path
{
  struct V { int v; };
  struct A : public virtual V {};
  // V is a direct base class of D, but the path of greatest access is the
  // public one through A.
  struct D : private virtual V, public A {};

  int f(D &d) { return d.v; }
}

namespace dominance
{
  struct V { int f() { return 1; } int g() { return 1; } };
  struct B : virtual V { int f() { return 2; } };
  struct C : virtual V {};
  struct D : B, C {};
  struct E : C, B {};

  static_assert(is_same<decltype(&D::f), int (B::*)()>);
  static_assert(is_same<decltype(&E::f), int (B::*)()>);
  static_assert(is_same<decltype(&D::g), int (V::*)()>);
}

namespace static_member_in_distinct_subobjects
{
  struct V { static constexpr int x = 1; typedef int T; enum { e = 2 }; };
  struct A : private virtual V {};
  struct C : V {};
  // The same static member, type, and enumerator are found in the virtual V
  // subobject (privately) and in the V subobject of C (publicly).
  struct D : A, C {};
  struct E : C, A {};

  static_assert(D::x == 1 && D::e == 2 && is_same<D::T, int>);
  static_assert(E::x == 1 && E::e == 2 && is_same<E::T, int>);
}

namespace deep_template_chain
{
  template<int N>
  struct L : L<N - 1> {
    static constexpr int total = L::root_value + N;
  };
  template<>
  struct L<0> {
    static constexpr int root_value = 1000;
    static constexpr int total = root_value;
  };

  static_assert(L<50>::total == 1050);
  static_assert(L<50>::root_value == 1000);
}
