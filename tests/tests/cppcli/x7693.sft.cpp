//type:fp
//options_all:--cppcli
// Reduced from ca_predefined_ca_ParamArray_misc_indirect_call.001_001.C:
using namespace System;
struct B {
  virtual void func(...array<int>^ arg)
  {
  }
};
typedef void ( B::*PF)(...array<int>^ arg);
int main() {
  B* b = new B;
  PF pf = &B::func;

  b->func(30, 40);
  (b->*pf)(30, 40);
}
