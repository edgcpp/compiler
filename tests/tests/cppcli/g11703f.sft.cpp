//remark:C++/CLI in-class initializers
//options:--cppcli -tused --c++0x;fn
//eccp_command:eccp_cp_gen_be

template<class T> ref struct S {                                                
  static auto x = y;                                                            
  static T y = 2;                                                               
};
