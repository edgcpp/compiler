//type:fp
//options_all:--cppcli
// Operator overloading: lookup in class of second operand
ref class A {
public:
  static int operator +(int, A);
  A(const A%);
  A();
};
int main() {
  A ^h = gcnew A;
  int i = 1 + *h;
}
