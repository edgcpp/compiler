//remark:Microsoft attributes on member templates
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

[attribute(AttributeTargets::Class | AttributeTargets::Method, AllowMultiple=true)]
public  ref class MyAttr {
public:
  MyAttr(Int32 i): i(i) {}
  Int32 i;
};

public ref struct A {
public:
  template <class T>[MyAttr(0)] Int32 foo() {
    return 0;
  }
};

void f(A^ a) {
  a->foo<Int32>();
}