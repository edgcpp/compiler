//remark:C++/CLI static member operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class X {
  template<class T> static int operator+(T, T);
};

