//remark:C++/CLI accessors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class B {
 property int P[int] { int get(int); }
 property int P { int get(); }
 void get(); // error: "get" has already been declared in the current scope
};
