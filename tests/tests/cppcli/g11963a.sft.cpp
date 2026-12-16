//remark:C++/CLI sealed constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

   generic <class T> ref struct C {
       generic <class U> where U : T virtual void f() {}
   };
   void g(C< array<int>^ > ^h) {
     h->f<array<int>^>();
   }
