//type:fp
//options_all:--cppcli
// Static conversion functions
ref class A {
public:
  static operator int&(A ^);
  A(const A%);
  A();
};
void f(int &);
void f(void *);
int main() {
  f(gcnew A());
}
