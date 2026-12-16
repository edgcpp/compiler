//remark:C++/CLI member operators
//options:--cppcli -r;fp
//eccp_command:eccp_cp_gen_be

  ref struct S {
    int operator*();  // Now triggers a remark.
  };
  int f(S ^h) {
    return *h;  // Calls S::operator*.
  }
