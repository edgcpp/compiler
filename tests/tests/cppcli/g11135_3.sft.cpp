//remark:C++/CLI selective overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<class T> ref struct B {
};
template<class T> ref struct D: B<T> {
  virtual void f() = g;
};

