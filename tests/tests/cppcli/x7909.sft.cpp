//type:fn
//options_all:--cppcli
// EDGcpfe/12230
// Chains of operator-> functions starting from a handle
ref struct B {
        int foo();
};
ref struct C {
//        B^ operator ->();
};
ref struct R {
      void foo();
        C^ operator ->();
};

R ^f();
int main()
{
        int i = f()->foo();
}
