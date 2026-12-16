//type:fp
//options_all:--cppcli
// Static conversion functions, builtin operators
ref class A {
public:
  static operator int(A ^);
  A();
};
int main() {
  A ^h = gcnew A();
  h + h;
}
