/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
// hide-by-sig lookup
interface struct A {
 void f();
};
ref struct B {
 virtual int f(int);
};
ref struct C : A, B { virtual void f(); };
template <class T> auto g(T ^h) -> decltype(h->f(1)) {return 0;}
int main() {
 C ^h = nullptr;
 int i = g(h);
}
