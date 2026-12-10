//remark:C++/CLI and anonymous unions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

using namespace System;
ref struct R {};
typedef R ^MYTYPE;

generic<class T>
where T : System::Object
ref struct T1
{
        value struct T3
        {
        public:
                union {MYTYPE hr;};  // C2848, C3183, C3126
        };
};


template<typename T>
value struct T2
{
        ref class T4
        {
        public:
                union SomeUnion {MYTYPE hr;};  // C3183, C3126
        };
};
