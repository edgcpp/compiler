//type:fp
//options_all:--cppcli
// Delegate gcnew
// From ECMA-372 27.2
delegate void D(int x);
ref struct Test {
  static void M1(int i) {}
  void M2(int i) {}
};
int main() {
  D^ cd1 = gcnew D(&Test::M1);  // static function
  Test^ t = gcnew Test;
  D^ cd2 = gcnew D(t, &Test::M2); // instance function
}

