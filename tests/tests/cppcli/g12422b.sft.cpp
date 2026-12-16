//remark:C++/CLI operator importing
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

delegate bool D(double, double);

extern "C" int printf(char const*, ...);

int main() {
  D ^hd = gcnew D(&System::Double::operator==);
  printf("%d %d\n", hd(1.0, 1.0), hd(2.0, 1.0));
}
