//type:fp
//options_all:--cppcli
// Inaccessible conversion functions are ignored
// EDGcpfe/12185
ref struct A {};
ref struct B: A { };
ref struct R {
  static operator B^(R^);
private:
  static operator A^(R^);
};
int main() {
  R^ r = gcnew R();
  A^ a = r;
}
