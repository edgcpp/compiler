/* Created on 10/18/11. */
/* GNATS entry EDGcpfe/12257. */
//options_all:--cppcli
//type:fp
// VSW:431060 __super violates the no-interface-lookup rule for properties

using namespace System;

interface struct I{
  property int p{ int get(); }
};

ref struct A:I{
  virtual property int p{ int get(){ return 42; } }
};

ref struct B: A,I{
  int foo(){ return __super::p; }  //this call should not be ambiguous
};


int main(){
  B b;
  return b.foo()-42;
}
