//remark:C++/CLI
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

template<class T> struct TC { };
//generic<class T> ref struct GC { };

struct Foo {
        void TC<int>();
//      void GC<int>();
};
