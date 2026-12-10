//type:fp
//options_all:--cppcli
// Delegate gcnew
// From ECMA-372 8.7
using namespace System;
delegate void MyFunction(int value);
public ref struct A {
  static void F(int i) { Console::WriteLine("F:{0}", i); }
};
public ref struct B {
  void G(int i) { Console::WriteLine("G:{0}", i); }
};
int main() {
  MyFunction^ d;
  d = gcnew MyFunction(&A::F);
  d(10);
  B^ b = gcnew B;
  d += gcnew MyFunction(b, &B::G);
  d(20);
  d += gcnew MyFunction(&A::F);
  d(30);
  d -= gcnew MyFunction(b, &B::G);
  d(40);
}
