//remark:C++/CLI 
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct S {
  event D^ e;
};

void f(S ^h) {
  h->e::raise();
  h->e();  // Should complain about S::e::raise being inaccessible.
}

