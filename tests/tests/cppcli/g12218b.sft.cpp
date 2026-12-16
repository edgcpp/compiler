//remark:C++/CLI generic overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

generic <class T> public interface struct I {
        generic <class U> int foo(U);
};

public ref struct A : public I<int> {
        generic <class T> virtual int foo( T t ) { return 2; }
};

