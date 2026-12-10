/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
//options_all:--cppcli
// hide-by-sig lookup
interface struct A {
 void f();
};
interface struct B {
 virtual int f(int);
};
interface struct C : A, B { virtual void f(); };
template <class T> auto g(T ^h) -> decltype(h->f(1)) {}
template <class T> auto g2(T ^h) -> decltype(h->f()) {}
int main() {
 C ^h = nullptr;
 int i = g(h);
 int i2 = g2(h);
}
