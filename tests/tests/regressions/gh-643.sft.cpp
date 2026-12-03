//type:fp
//options_all:--diag_suppress=declared_but_not_referenced,unreferenced_function_param
//options::--remarks:--diag_warning=local_variable_hidden,variable_hides_entity
//remark: Name-hiding remarks enabled by options or diagnostic pragmas

// The lookup that detects a local variable or parameter hiding another
// variable, a field, or a static data member is done only when one of the
// two "declaration hides" diagnostics would be issued.  These diagnostics
// are remarks by default, so make sure they are still issued when enabled
// on the command line or by diagnostic pragmas, including in template
// instantiations, and not issued when suppressed.

int g;

struct S {
  int m;
  static int sm;
  void f(int m);
  void h();
};

void S::f(int m) {  // Hides S::m (with --remarks and --diag_warning).
}

void S::h() {
  int sm;           // Hides S::sm (with --remarks and --diag_warning).
}

void f1() {
  int g;            // Hides ::g (with --remarks and --diag_warning).
  {
    int g;          // Hides local g (with --remarks and --diag_warning).
  }
}

template <class T> void t1(T g) {  // Hides ::g in t1<int>.
  {
    T g;            // Hides parameter g in t1<int>.
  }
}

template void t1(int);

#pragma diag_suppress local_variable_hidden
void f2() {
  int g;            // Hides ::g (with --remarks and --diag_warning).
  {
    int g;          // Suppressed.
  }
}
#pragma diag_default local_variable_hidden

#pragma diag_warning local_variable_hidden
void f3() {
  int g;            // Hides ::g (with --remarks and --diag_warning).
  {
    int g;          // Warning with all options.
  }
}
#pragma diag_default local_variable_hidden

#pragma diag_warning variable_hides_entity
void f4(int g) {    // Warning with all options.
}

template <class T> void t2(T g) {  // Warning with all options in t2<int>.
}
#pragma diag_default variable_hides_entity

template void t2(int);

#pragma diag_suppress variable_hides_entity,local_variable_hidden
void f5(int g) {    // Suppressed.
  {
    int g;          // Suppressed.
  }
}
#pragma diag_default variable_hides_entity,local_variable_hidden
