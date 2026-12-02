//type:cn
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

import foo;

/* A thread_local variable cannot be used in a constant expression, so taking
   its address here must be rejected:  that pins the thread_local trait of the
   imported variable (an imported plain static variable would be accepted). */
constexpr int *p = &counter;

/* Static data members are not yet written to module interface files. */
int array[S::member];

int main() {
  return 0;
}
