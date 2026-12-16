//type:fp
//options_all:--cppcli
// Conversion functions, builtin operators
ref class B { };
ref class A {
public:
  operator B ^();
  A();
  A(const A%);
};
void f(B ^);
int main() {
  A ^h = gcnew A();
  B ^hb = gcnew B;
  int i = 1;
  i ? *h : hb;
}
