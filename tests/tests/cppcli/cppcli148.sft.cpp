/* Created on 11/03/11. */
/* GNATS entry EDGcpfe/12361. */
//options_all:--cppcli
//type:fn
generic <typename T> ref class A {};

enum MyEnum
{
Value1,
Value2
};

int main() {
A<MyEnum>^ a;
}
