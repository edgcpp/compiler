//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* A variable with C language linkage keeps it when imported:  the importing
   translation unit refers to the C-named symbol that the interface unit
   defines, so this links. */
int main() {
  return api::counter - 42;
}
