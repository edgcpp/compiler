//remark:C++/CLI delegate class types derive from System::MulticastDelegate
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate void D();

void f(System::MulticastDelegate ^);

void g(D ^hD) {
  f(hD);
}
