//type:fp
//options_all:--cppcli
// for-each with property as iterator
ref class A {
  static property int i;
public:
  void f() {
    int a[5];
    for each (i in a) {}
  }
};
int main() {
  A ^h = gcnew A;
  h->f();
}
