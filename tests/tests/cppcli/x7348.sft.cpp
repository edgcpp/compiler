//type:cn
//options_all:--cppcli
// EDGcpfe/11367
// static conversion functions
ref struct A {
  static operator int(A %, int);
};
int main() {
  A ^h = nullptr;
  (void)int(*h);
}
