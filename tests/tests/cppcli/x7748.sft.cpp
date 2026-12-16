//type:fp
//options_all:--cppcli
// for-each using previously-declared variable as iterator
// EDGcpfe/12142
ref class A {
public:
  int i;
  void f() {
     int x[5] = { 0 };
     for each (i in x) {}
  }
};
int main() {
  A ^h = gcnew A;
  h->f();
}
