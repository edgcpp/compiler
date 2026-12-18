//type:rp
//options:--c++03 --strict:--c++11 --strict:--c++20 --strict
//remark:va_arg retrieves a class passed by value through an ellipsis.

#include <stdarg.h>

struct X { int m; };

#if __cplusplus >= 201103L
// Trivially copyable, but not a C++03 POD.
struct Y { int m = 2; };
#endif

bool check(int last, ...) {
  va_list args;
  va_start(args, last);
  int i = va_arg(args, int);
  X x = va_arg(args, X);
#if __cplusplus >= 201103L
  Y y = va_arg(args, Y);
#endif
  va_end(args);
  bool ok = i == 1 && x.m == 1;
#if __cplusplus >= 201103L
  ok = ok && y.m == 2;
#endif
  return ok;
}

int main() {
  X x = {1};
#if __cplusplus >= 201103L
  Y y;
  return !check(0, 1, x, y);
#else
  return !check(0, 1, x);
#endif
}
