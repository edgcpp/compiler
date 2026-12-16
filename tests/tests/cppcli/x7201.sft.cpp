//type:cn
//options_all:--cppcli
// Hide-by-sig lookup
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
R2 r2;
r2.foo(); // VC states: error C2039: 'foo' : is not a member of 'R2'
R3 r3;
r3.foo(); 
}
