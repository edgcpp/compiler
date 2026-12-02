//type:cp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* The thread_local variable is usable (with thread storage duration). */
int bump() { return ++counter; }

/* The pointer-to-member variable is written with a valid type. */
int fetch(S &s) { return s.*member_ptr; }

/* The const variable with a runtime initializer is usable outside of
   constant expressions. */
int get_runtime() { return runtime_value; }

int main() {
  return 0;
}
