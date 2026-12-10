//type:cn
//options_all:--cppcli
// EDGcpfe/12489
// Function that was skipped because inaccessible provided in diagnostic
ref class MyStaticClass
{
static int foo(int a, int b)
{
return a + b;
};
};
 
void Test()
{
MyStaticClass::foo(1,2);
}
