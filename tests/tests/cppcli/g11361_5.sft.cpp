//remark:C++/CLI scoped enum operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

enum struct E { e, f, g };
enum struct F { e, f, g };

void h(E x, F y) {
  x+1;
  x+y;
  1+x;
}

