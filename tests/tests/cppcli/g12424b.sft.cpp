//remark:C++/CLI accessors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class A {
 void get();
 property int P; // no error because the property is declared after the function
};

ref class B {
 property int Q;
 property int P;
 void get(); // error: "get" has already been declared in the current scope
};
