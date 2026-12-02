//type:cp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* The thread_local variable is usable (with thread storage duration), and the
   constexpr variable with an unwritable initializer is usable outside of
   constant expressions (its value comes from the interface object). */
int bump() { return ++counter; }

double scaled() { return ratio * 2; }

int main() {
  return 0;
}
