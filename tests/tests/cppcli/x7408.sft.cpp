//type:fn
//options_all:--cppcli
// Delegate gcnew
delegate void D(int, float);
ref class A {
public:
  void f(int);
};
int main() {
  &A::f;
}
