//type:fp
//options_all:--cppcli
// EDGcpfe/12488
void Foo(char x) {}
void Foo(void (&r)() ) {}
void f();
void Test()
{
int k; int r;
Foo(f);

}
