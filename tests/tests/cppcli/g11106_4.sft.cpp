//remark:C++/CLI literal/initonly fields
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<typename T> ref struct S {
  literal T N = 3;
  initonly T X;
};

void f() {
S<int> s;
S<int const> s2;
}

