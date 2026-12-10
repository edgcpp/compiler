/* Created on 04/12/11. */
/* GNATS entry EDGcpfe/11358. */
//options_all:--cppcli
//type:fn
value class A { };
template <class T> auto f1(T p) -> decltype(T::typeid,p);
template <class T> auto f2(T p) -> decltype(A::typeid,p);
template <class T> auto f3(T p) -> decltype(p::typeid,p);
int main() {
 A a;
 f1(a);
 f2(a);
 f3(a);
}
