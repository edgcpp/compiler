//type:fp
//options_all:--cppcli
// EDGcpfe/12060
// From Microsoft test suite foreach_generics_var.003_001.C
using namespace System;
using namespace System::Collections;
public ref class Base {
  public:
    operator int() {return 100;}
};
void f() {
  Base^ c;
  Console::WriteLine((int)c);
  if( 100 != c );
}
