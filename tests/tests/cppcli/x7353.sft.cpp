//type:fp
//options_all:--cppcli
// EDGcpfe/11649
value struct A {
  void f();
};
int main() {
  A ^h = nullptr;
  h->f();
  (*h).f();
}
