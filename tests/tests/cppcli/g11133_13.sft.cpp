//remark:C++/CLI delegate types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


using System::Console;

typedef delegate void MyFunction(int value) DFT;  // define a delegate type
delegate void DelegateT(int value);	// define a delegate type

//typedef MyFunction DFT;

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

  B^ b = gcnew B; d += gcnew MyFunction(b, &B::G); d(20);

  d += gcnew MyFunction(&A::F); d(30);

  d -= gcnew MyFunction(b, &B::G); d(40);

  int ^hi;
  *hi;

  DFT ^d2;
  //*d2;
}
