//type:fp
//options_all:--cppcli
// Boxing/unboxing, cv-qualifiers
int main() {
  int a = 0;
  const int ^h = a;
  const int ca = 0;
  int ^h2 = ca;
  static_cast<int>(h);
  static_cast<const int>(h2);
}
