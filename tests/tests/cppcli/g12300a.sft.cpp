//remark:C++/CLI
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class X {};

int a[__is_ref_class(X)];

