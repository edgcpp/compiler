//remark:C++/CLI static data member constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct R {
  static int x[] = {1};
};

struct S {
  static int ^h;
  static int %tr;
};

