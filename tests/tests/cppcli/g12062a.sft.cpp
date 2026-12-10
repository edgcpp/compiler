//remark:C++/CLI initonly initializers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
public value struct A {
initonly static Object^ o = 1;
};
