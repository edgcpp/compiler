//remark:C++/CLI named overriding in interfaces
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

        interface struct I { void f(); };
        interface struct J: I { void g() = I::f; };
        ref struct R: J {
          virtual void g();  // Implements both J::g and I::f
        };
