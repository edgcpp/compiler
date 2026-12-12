//type:cn
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --gnu_version=150100 --modules

import foo;

/* An array with an unspecified bound stays incomplete when imported, so its
   size cannot be taken. */
int size = sizeof(unknown);

int main() {
  return 0;
}
