//type:fp
//options_all:--cppcli
// Boxing/unboxing, cv-qualifiers
value class A {};
int main() {
  A a;
  const A ^h = a;
  const A ca;
  A ^h2 = ca;
  static_cast<A>(h);
  static_cast<const A>(h2);
}
