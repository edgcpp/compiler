//type:fp
//options_all:--cppcli
// Unboxing
value class A {};
int main() {
  int ^h = 1;
  static_cast<int>(h);
  System::Object ^h2 = nullptr;
  //static_cast<int>(h2);
  const int ^h3 = nullptr;
  static_cast<int>(h3);
  //static_cast<const A>(h2);
  const A^h4 = nullptr;
  static_cast<A>(h4);
}
