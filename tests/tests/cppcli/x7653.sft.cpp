//type:fp
//options_all:--cppcli
// Conversion functions (base on Microsoft conversions_native_001_001.C)
using namespace System;
public ref class A {
public:

  A() { }
  operator int() { return 0; }
  static operator int(A) { return 1; }
  };

int main() {
        A ^obj;
        int val = obj;
        return val;
}
