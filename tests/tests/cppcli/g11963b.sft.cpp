//remark:C++/CLI sealed constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

generic <class T> ref struct C {
       generic <class U> where U : T virtual void f() {}
   };
   ref struct D : public C< array<int>^ > {
       generic <class U> /*where U : array<int>*/ virtual void f() override {}
   };
