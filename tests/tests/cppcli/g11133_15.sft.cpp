//remark:C++/CLI delegate types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


//VC10 accepts this.  See ECMA-372 34.14.
delegate void D();

void f(D ^hd) {
  hd->BeginInvoke(nullptr, nullptr);
  hd->EndInvoke(nullptr);
}
