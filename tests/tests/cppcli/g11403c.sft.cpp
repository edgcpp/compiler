//remark:C++/CLI property constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct B {
  int operator[](int);
};
ref struct D: B {
  property int default[int] {
    int get(int);
  }
};
