//type:fp
//options_all:--cppcli
// initonly
value class V {
public:
  void f();
};
ref class A {
public:
  initonly V ii;
};
int main() {
  A ^h = gcnew A();
  h->ii.f();
}

