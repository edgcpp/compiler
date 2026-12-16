//type:fp
//options_all:--cppcli
// Delegate gcnew
// From ECMA-372 27.2
delegate double DoubleFunc(double x);
ref struct A {
  static float Square(float x) {
    return x * x;
  }
  static double Square(double x) {
    return x * x;
  }
};
int main() {
  DoubleFunc^ f = gcnew DoubleFunc(&A::Square);
}

