//remark:C++/CLI handles and references
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct R {
  static int ^shi;
} r;

int ^R::shi;

void f() {
  static R r;
  static int ^hi;
}

