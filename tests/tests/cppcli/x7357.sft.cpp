//type:fn
//options_all:--cppcli
// gcnew
ref struct A {
  A(int);
};
int main() {
  A ^h = gcnew A();
}
