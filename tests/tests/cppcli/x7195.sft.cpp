//type:fp
//options_all:--cppcli
// Array covariance conversion
using namespace cli;
ref class B {};
ref class D: B {};
int g(array <B^> ^b) { return 0; }
void g(System::Array ^) {}
void f() {
 array <D^> ^d = nullptr;
 int i = g(d);
}
