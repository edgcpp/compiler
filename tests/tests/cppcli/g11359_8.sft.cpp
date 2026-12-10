//remark:C++/CLI 
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct S {
  static event D^ e;
};

void f(...) {
  f(S::e);
  sizeof(S::e);
  (void)(S::e);
}

