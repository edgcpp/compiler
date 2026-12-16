//remark:C++/CLI interface use restrictions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {};

I i;

ref struct R {
  I i;
  I j[2];
};

I g();

void f(I i) {
  try {
    g();
  } catch (I x) {
  }
}


struct S {
  static I si;
};

