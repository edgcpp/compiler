//type:fp
//options_all:--cppcli
// Static conversion functions
ref class A {
public:
  static operator A(int);
  A(const A%);
};
int main() {
  A a = A(1);
}

