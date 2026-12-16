//remark:C++/CLI selective overriding
//options:--cppcli -tused;fp
//eccp_command:eccp_cp_gen_be

ref class B { virtual void f() abstract; };
template<class T> ref struct D: T {
  virtual void g() override = T::f;
};
template ref struct D<B>;

