//type:fp
//options_all:--cppcli
// EDGcpfe/12181
// Reduced from Microsoft conversions_conversion_functions_native.002_001.C:
struct S;
public value struct V {
  static operator S(V);
};
public ref struct R {
  static operator S(R^);
};
struct S {
  S();
  S(V);
  S(R^);
};

void f(S) { }

int main() {
  V v;
  f(v);
}
