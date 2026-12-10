//remark:C++/CLI trivial properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  property int i;
};

void f(S ^h) {
  ++h->i;
}

ref struct X {
  property S p { void set(S); }
};
