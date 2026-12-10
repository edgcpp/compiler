//remark:C++/CLI attributes on function templates
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
template<class T>
[returnvalue:MyAttr(100)]
int* foo() {return nullptr;};
