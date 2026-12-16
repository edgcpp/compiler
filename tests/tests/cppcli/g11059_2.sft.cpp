//remark:C++/CLI static member operators
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct A {};                       
ref struct B {};                                                     
struct S {                                                                     
  static int operator+(S &a, B ^b);                                            
};

