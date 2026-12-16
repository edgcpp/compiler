//remark:C++/CLI elaborated managed class names
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<class T> void  func4(T t);
value struct V {};
int main() {
  V v;
  void (__clrcall *funcp45) (value struct V) = &func4<value struct V>;
  funcp45(v);
}

