//type:fn
//options_all:--cppcli
// No boxing after conversion function
value struct V {};

enum class E {};

ref struct R
{
  R() {}
  operator   V() { return V(); }
  operator   E() { return E(); }
  operator int() { return 0; }
};

int main()
{
  V   ^v = R();
  E   ^e = R();
  int ^i = R();
}
