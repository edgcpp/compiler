//remark:C++/CLI events and delegate type completeness
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate void D();
ref struct C {
  event D^ ping {
    void add(D^);
    void remove(D^);
  }
  int i;
};
void f(C^ hc) {
  hc->i = 1;
}
