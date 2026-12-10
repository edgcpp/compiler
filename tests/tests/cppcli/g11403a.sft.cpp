//remark:C++/CLI property constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class A {
public:
 property int default[int] { }
 int operator [](int) { return 1; };
};
