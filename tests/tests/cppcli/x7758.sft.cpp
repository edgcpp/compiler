//type:fn
//options_all:--cppcli
// for-each with property as iterator
delegate void D(int);
ref class A {
  static event D^ e;
public:
  void f() {
    int a[5];
    for each (e in a) {}
  }
};
int main() {
  A ^h = gcnew A;
  h->f();
}
