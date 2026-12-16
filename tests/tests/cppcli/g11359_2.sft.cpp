//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct S {
  static event D^ e;
};

void f(D ^action) {
  S::e::add(action);
  S::e += action;
}

