//type:fp
//options_all:--cppcli
// EDGcpfe/11706
// static conversion functions, surrogates
typedef void (*F)();
ref class A {
public:
  static operator F (A);
  A(const A%);
};
int main() {
  A ^h = nullptr;
  (*h)();
}
