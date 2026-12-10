//type:fp
//options_all:--cppcli
// Argument-dependent lookup and handles
namespace N {
  ref class A {
  };
  void f(A^);
}
int main() {
  N::A ^h = gcnew N::A;
  f(h);
}
