//remark:C++/CLI delegate types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

delegate void F();
void g() {
  F *p;
  F &r;
  F %tr;
}
ref class X {
};

