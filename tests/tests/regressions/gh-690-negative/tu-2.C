template <class T> concept C = true;
template <class T> concept D = true;

namespace m {
  template <class T> requires C<T> struct R { long a; };
  template <C T> struct S { long a; };
  template <class T> struct P;
  template <C T> struct P<T*> { long a; };
  template <class T> requires C<T> struct P<T&> { long a; };
  template <D T> struct W;
}
