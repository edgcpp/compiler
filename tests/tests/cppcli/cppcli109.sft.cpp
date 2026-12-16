/* Created on 08/05/11. */
/* GNATS entry EDGcpfe/11858. */
//options_all:--cppcli
//type:fp
generic <typename T> ref class A {};
generic <typename T> where T: ref class ref class B {};

template <class T> A<T>^ f(A<T>^ a) { return a; }
template <class T> B<T>^ f(B<T>^ b) { return b; }
