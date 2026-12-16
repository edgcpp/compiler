//remark:Top-level C++/CLI visibility specifiers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<class T> public struct S { struct N {}; };

S<int>::N sn;


