//type:fn
//options_all:--cppcli --c++11_sfinae
// Delegate gcnew
delegate void D(int, float);
ref class A {
public:
 void f(int);
 void f(int, float);
};
int main() {
  A ^h = nullptr;
  gcnew D(h, &A::f, 1);
}
