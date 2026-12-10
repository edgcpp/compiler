//type:fp
//options_all:--cppcli
// EDGcpfe/12230
// operator-> functions starting from a handle
ref struct B {
  int foo();
};
ref struct R : B {
  B% operator ->();
};
R ^f();
int main() {
  int i = f()->foo();
}
