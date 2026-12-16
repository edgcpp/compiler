//remark:C++/CLI scoped enum operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

enum class E { e };

void f(E x) {
  ++x;
  x++;
  --x;
  x--;
}
