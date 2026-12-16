//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct S {
  event D^ e;
};

D^ g();

void f(S ^h) {
  h->e += g();
}

