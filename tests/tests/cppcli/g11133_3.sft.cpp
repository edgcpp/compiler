//remark:C++/CLI delegate types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate int D();

int f(D ^hd) {
  return hd();
}

int g(D ^hd) {
  return hd->Invoke();
}

