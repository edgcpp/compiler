//type:fp
//options_all:--cppcli
// EDGcpfe/11364
// Disallow certain conversions on managed classes
value class C {};
value class E {
public:
  operator C() { return C(); } };
void F(C c) {}
int main() {
  E e;
//  F(C(e)); // error - no constructor of C matches parameter
  F((C)e); // Okay: not functional notation
}
