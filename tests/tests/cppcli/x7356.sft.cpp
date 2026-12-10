//type:fp
//options_all:--cppcli
// gcnew
ref struct A { };
int main() {
  A ^h = gcnew A();
}
