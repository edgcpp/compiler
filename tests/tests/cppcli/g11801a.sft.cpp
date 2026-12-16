//remark:C++/CLI copy constructors
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class R {};

void f(R ^h) {
  h = gcnew R();
  h = gcnew R(*h);
}
