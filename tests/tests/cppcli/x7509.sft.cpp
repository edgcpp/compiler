//type:fp
//options_all:--cppcli
// Conversion functions, builtin operators
ref class B { };
ref class A {
public:
  static operator B ^(A);
  A();
  A(const A%);
};
void f(B ^);
int main() {
  A ^h = gcnew A();
  f(*h);
}
