//type:fp
//options_all:--cppcli -tused
// hide-by-sig lookup
interface struct A {
virtual void f();
};
ref struct B {
virtual int f(int);
};
ref struct C : A, B { virtual void f(); };
template <class T> auto g(T ^h) -> decltype(h->f(1)) { return 1; }
int main() {
C ^h = nullptr;
int i = g(h);
}
