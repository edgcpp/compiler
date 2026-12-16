//remark:C++/CLI override semantics
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct a {
 virtual void func();
};

interface class b {
 virtual void func();
};


ref struct c1 : a, b {
 //virtual void func(); // error C4485: 'c1::func' : matches base ref class method 'a::func', but is not marked 'new' or 'override'; 'new' (and 'virtual') is assumed
};

ref struct c2 : a, b {
 //virtual void func(); // error C4485: 'c2::func' : matches base ref class method 'a::func', but is not marked 'new' or 'override'; 'new' (and 'virtual') is assumed
 virtual void ff() = a::func; // Overrides a::func
};

ref struct c3 : a, b {
 //virtual void func(); // error C4485: 'c3::func' : matches base ref class method 'a::func', but is not marked 'new' or 'override'; 'new' (and 'virtual') is assumed
 virtual void ff() = b::func; // Overrides b::func
};


ref struct d1 : a, b {
 virtual void func() new; // Overrides only b::func; no warning for 'incorrect use of override specifier'
};

ref struct d2 : a, b {
 virtual void func() new; // Overrides b::func; no warning for 'incorrect use of override specifier'
 virtual void ff() = a::func; // Overrides a::func
};

ref struct d3 : a, b {
 virtual void func() new; // Does not override anything
 virtual void ff() = b::func; // Overrides b::func
};


ref struct e1 : a, b {
 virtual void func() override; // Overrides a::func and b::func; no warning for 'incorrect use of override specifier'
};

ref struct e2 : a, b {
 //virtual void func() override; // error C3764: 'e2::func': cannot override base class method 'a::func' because the base method is explicitly overridden by 'e2::ff'
 virtual void ff() = a::func; // Overrides a::func
};

ref struct e3 : a, b {
 virtual void func() override; // Overrides a::func
 virtual void ff() = b::func; // Overrides b::func
};

