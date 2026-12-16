//remark:C++/CLI default indexed properties from metadata
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
using System::Collections::ArrayList;
void f() {
  System::Collections::ArrayList^ a;
  a->default[0];
}
ref class A : public ArrayList {
  void f() {
    ArrayList::default[0];
  }
};
