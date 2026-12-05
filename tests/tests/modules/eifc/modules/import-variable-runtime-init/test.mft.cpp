//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* Looking for a constant value of each variable, as these expressions do,
   must not make this translation unit define the variables as well. */
int probed() {
  int ok = counter == 1 && widget.value == 1 && lazy_value == 1 &&
           tracked.value == 1;
  return ok ? 0 : 1;
}

int main() { return probed(); }
