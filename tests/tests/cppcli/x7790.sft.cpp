//type:fp
//options_all:--cppcli
// EDgcpfe/12272
// Reduced from Microsoft transitions_doublethunking_DTep_1_001.C
void func() {}
struct A {
        void method() {}
};

void (*gpf)() = &func;                // get the native entry point for func
void (__clrcall *gpf_clr)() = &func;  // get the managed entry point for func
void (A::*gpm)() = &A::method;        // get the native entry point for func
void (__clrcall A::*gpm_clr)() = &A::method;  // get the managed entry point for func
