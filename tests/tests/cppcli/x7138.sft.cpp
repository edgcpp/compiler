//type:cn
//options_all:--cppcli
// hide-by-sig lookup does not apply if name is not called
interface struct A {
  void f(int);
};
ref struct B {
  void f();
};
ref struct C : A, B { };
int main() {
  C ^h = nullptr;
  h->f;
}
