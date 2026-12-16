//remark:C++/CLI and implicit __clrcall conventions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

value struct V {
  static void f(int^);
};

typedef void (*PF)(int^);

int main() {
  V v;
  v.f(nullptr);
  PF pf = &(v.f);
}

