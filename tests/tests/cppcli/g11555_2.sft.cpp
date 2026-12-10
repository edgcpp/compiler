//remark:C++/CLI overriding semantics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface class a {
      virtual void func();
};

interface class b {
      virtual void func();
};

interface class c {
      virtual void ff();
};

ref struct d : a, b, c {
 virtual void func();
 virtual void ff() = a::func; 
};
