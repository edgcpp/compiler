//type:fp
//options_all:--cppcli
// Address of static member function of managed class has __clrcall
// calling convention
ref class R {
public:
  static void f(int);
};
int main() {
  void (__clrcall *p)(int) = R::f;
}
