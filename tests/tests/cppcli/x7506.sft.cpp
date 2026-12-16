//type:fp
//options_all:--cppcli
// Operator overloading with handles
ref class A {
public:
  A();
};
int operator +(A ^, A^);
int main() {
  A ^h = gcnew A();
  h + h;
}
