//type:fp
//options_all:--cppcli
// Static conversion functions
ref class B { };
ref class A {
public:
  static operator A%(int);
  A();
  A(const A%);
};
int main() {
  A a = 1;
}
