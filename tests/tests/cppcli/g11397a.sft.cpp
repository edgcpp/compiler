//remark:C++/CLI named overriding
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

interface struct I
{
 virtual void foo();
};
ref struct B
{
 virtual void foo();
};
ref struct R1 : B
{
 virtual void baz() = B::foo {};
};
ref struct R2 : I
{
 virtual void bar() = I::foo {}
};
ref struct R3 : B, I
{
 virtual void baz() = B::foo;
 virtual void bar() = I::foo {}
};

int main()
{
 R1 r1;
 r1.foo();
#ifdef NEG
 R2 r2;
 r2.foo(); // VC states: error C2039: 'foo' : is not a member of 'R2'
#endif
 R3 r3;
 r3.foo(); // EDG (drop 5) states: error: "R3::foo" is ambiguous
}
