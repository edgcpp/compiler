//type:fp
//options_all:--cppcli
// Unboxing
interface class I {};
value class A : I {};
int main() {
  A a;
  A ^h = a;
  I ^h2 = h;
  static_cast<A>(h2);
}
