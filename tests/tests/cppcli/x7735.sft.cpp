//type:fp
//options_all:--cppcli
// Param array matches in overload resolution
ref class A {
public:
  int f();
  void f(...array<int> ^);
};
int main() {
  A ^h = gcnew A;
  int i = h->f();
}
