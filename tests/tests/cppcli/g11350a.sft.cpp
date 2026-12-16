//remark:C++/CLI implicit base classes
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

value struct V {
  int x;
};

ref struct R {
  int x;
};

void f(System::Object^);
void f(System::ValueType^);

void g(V ^v, R ^r) {
  f((System::ValueType^)v);
  f(r);
}

