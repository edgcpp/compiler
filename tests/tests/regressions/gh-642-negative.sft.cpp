//type:fn
//options:--c++20:--c++20 --gnu_version 150200:--c++20 --clang_version 230100:--ms_c++20 --microsoft_version 1952
// Ambiguous member lookups through direct and indirect base classes must still
// be diagnosed when only direct base classes are examined at each level.

namespace two_direct_bases
{
  struct A { int m; };
  struct B { int m; };
  struct D : A, B {};

  int f(D &d) { return d.m; }            // Error: ambiguous.
}

namespace repeated_nonvirtual_base
{
  struct V { int v; };
  struct A : V {};
  struct B : V {};
  struct C : A {};
  struct D : C, B {};

  int f(D &d) { return d.v; }            // Error: ambiguous.
}

namespace virtual_and_nonvirtual_base
{
  struct V { int v; };
  struct A : V {};
  struct B : virtual V {};
  struct C : virtual V {};
  struct D : A, B, C {};

  int f(D &d) { return d.v; }            // Error: ambiguous.
}

namespace direct_and_indirect_nonvirtual_base
{
  struct V { int v; };
  struct A : V {};
  struct D : A, V {};

  int f(D &d) { return d.v; }            // Error: ambiguous.
}

namespace no_dominance
{
  struct V { int f(); };
  struct B : V { int f(); };
  struct C : V {};
  struct D : B, C {};

  // B::f does not dominate the V::f found through C, because V is not a
  // virtual base class.
  int g(D &d) { return d.f(); }          // Error: ambiguous.
}

namespace partial_dominance_of_static_member
{
  struct V { static constexpr int x = 1; };
  struct A : private virtual V {};
  struct C : V {};
  struct B : virtual C { static constexpr int x = 2; };
  // B::x dominates the V::x of the V subobject of C, but not that of the
  // virtual base class V, regardless of the order of the base classes.
  struct D1 : A, virtual C, virtual V, B {};
  struct D2 : virtual C, virtual V, B {};
  struct D3 : virtual C, A, B {};
  struct D4 : B, virtual V {};
  struct X : C, virtual V {};
  struct D5 : X, B {};

  int i1 = D1::x;                        // Error: ambiguous.
  int i2 = D2::x;                        // Error: ambiguous.
  int i3 = D3::x;                        // Error: ambiguous.
  int i4 = D4::x;                        // Error: ambiguous.
  int i5 = X::x;
  int i6 = D5::x;                        // Error: ambiguous.
}
