/* Created on 11/03/11. */
/* GNATS entry EDGcpfe/12361. */
//options_all:--cppcli
//type:fn
generic <typename T> where T: value class ref class A {
public:
	A(T x) { t = x; }
	T t;
};

enum MyEnum
{
Value1,
Value2
};

int main() {
A<MyEnum>^ a = gcnew A<MyEnum>(Value2);
}
