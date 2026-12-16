//type:fp
//options_all:--cppcli
// EDGcpfe/12176
// Param array matches in overload resolution
using namespace System;
struct A {};
A test3(Int32 i, ...);
A test3(Int32 i1, Int32 i2, ...);
int test3(...array<int> ^arr);
int main() {
  int i = test3(Int32::MaxValue - 1, Int32::MinValue + 1, 0);
     // Call ParamArray overload
}
