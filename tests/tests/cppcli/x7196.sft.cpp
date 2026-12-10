//type:fp
//options_all:--cppcli
// Array covariance conversion
using namespace cli;
ref class A {};
ref class B: A {};
ref class D: B {};
int g(array <B^> ^) { return 0; }
void g(array <A^> ^) {}
void g(System::Array ^) {}
void f() {
 array <D^> ^d = nullptr;
 int i = g(d);
}
