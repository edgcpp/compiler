//remark:C++/CLI pointer-to-member types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class A {};
int main() {
  void (A::*pmf)() = nullptr;
  int A::*pdm = nullptr;
}
