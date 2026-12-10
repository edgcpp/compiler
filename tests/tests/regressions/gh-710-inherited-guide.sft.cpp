//type:fp
//options:--c++23
//remark:A guide inherited through a constructor matching a declared guide
// Deduction through an inherited constructor uses guides transformed from
// those of the base class template.  Such a guide is not a declaration, so
// one with the same type as a declared guide of the derived class template
// is not a redeclaration (deduction prefers the declared guide).  This used
// to get a "redeclaration of deduction guide" error, whether the guide was
// declared before or after the deduction.
template<class X, class Y> constexpr bool same = false;
template<class X> constexpr bool same<X, X> = true;

template<typename T> struct C { template<typename U> C(U); };
C(int) -> C<char>;
template<typename T> struct B1 : C<T> { using C<T>::C; };
template<typename T> struct B2 : C<T> { using C<T>::C; };

B1(int) -> B1<char>;
static_assert(same<decltype(B1(1)), B1<char>>);

static_assert(same<decltype(B2(1)), B2<char>>);
B2(int) -> B2<char>;
static_assert(same<decltype(B2(1)), B2<char>>);
