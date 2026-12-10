//remark:C++/CLI attributes on templates and generics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
using namespace System::Runtime::InteropServices;


template <class T>
[Any(0)]
class A {
public:
        int foo() {
                return 1;
        }
};


generic <class T>
[StructLayout(LayoutKind::Auto)]
public value struct GV1 {
        System::Int32 i32;
        System::Char ch;
        System::Int64 i64;
        System::Int16 i16;
};


