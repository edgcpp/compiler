//remark:C++/CLI static properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  static property int P {
    int get();
  }
};

int main() {
  return S::P;
}
