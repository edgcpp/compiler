/* Created on 09/09/11. */
/* GNATS entry EDGcpfe/11821. */
//options_all:--cppcli
//type:fn
generic <typename T> ref class A {
  template<typename U> struct B { };
  template<typename U> void f(U);
};
