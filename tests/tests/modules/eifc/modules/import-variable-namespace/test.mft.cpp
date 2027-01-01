//type:cp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* Namespace-scoped exported variables are usable in constant expressions in
   importing translation units, whether the name is looked up through the
   namespace (ns::z) or, for ns::y, through the enclosing scopes from within
   the namespace (the initializer names ::x). */
static_assert(ns::z == 5, "");
static_assert(ns::y == 1, "");
static_assert(x == 1, "");

/* The namespace itself is visible without qualification. */
namespace ns2 = ns;

static_assert(ns2::z == 5, "");

int main() {
  return 0;
}
