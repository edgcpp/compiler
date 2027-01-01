//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20

import foo;

static_assert(constant == 7);

int main() {
  return variable + constant + ns::member + (message[0] == 'h' ? 0 : 1) - 54;
}
