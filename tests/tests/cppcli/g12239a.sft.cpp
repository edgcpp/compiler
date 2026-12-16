//remark:C++/CLI cv-qualified initonly members
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
public value class V {
public:
  enum class E { zero, one};
  V(int n) {}
};
public value class CLASSNAME
{
public:
#define SCS static
  initonly SCS Object^ const o2;
  initonly SCS const Object^ const o4;
  initonly SCS V^ const pV2;
  initonly SCS const V^ const pV4;
  initonly SCS const V v2 = V(0);
  initonly SCS const V::E e2;

  static CLASSNAME() {
    o2 = 1;
    o4 = 1;
    pV2 = V(1);
    pV4 = V(1);
    v2 = V(1);
    e2 = V::E::one;
  }
};

