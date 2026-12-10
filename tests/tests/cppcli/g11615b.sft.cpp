//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

        delegate void D();
        ref struct S {
         event D^ e {
           void add(D^);
           void remove(D^);
           void raise();
         }
        };

        void f(S ^h) {
         h->e::raise();
        }


