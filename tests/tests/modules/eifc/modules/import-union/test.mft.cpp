//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* A union type exported from a module interface can be used in an importing
   translation unit. */
int main() {
  U u;
  u.i = 4;
  return get(u) - 4;
}
