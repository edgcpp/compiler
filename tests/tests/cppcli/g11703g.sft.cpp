//remark:C++/CLI in-class initializers
//options:--cppcli -tused --c++0x;fp
//eccp_command:eccp_cp_gen_be

template<class T> ref struct S {
  ref struct N {
  static int z = y;
  static T y = []()->T { T x =2; return x; }();
  static void *x = nullptr;
  };
};

int main() {
  S<int>::N::y = 1;
};

