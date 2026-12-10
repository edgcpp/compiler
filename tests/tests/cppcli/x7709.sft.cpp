//type:fp
//options_all:--cppcli
// EDGcpfe/12211
// const_cast allow conversion from string literal to String^
using namespace System;
void f() {
  String ^h = const_cast<String^>("Sain uu");    // MS okay
  for each (char c in const_cast<String^>("Sain uu"));  // MS okay
}
