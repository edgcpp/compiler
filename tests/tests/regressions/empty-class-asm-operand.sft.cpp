//type:rp
//options:--c++14 --g++ --gnu_version=150000:--c++14 --clang --clang_version=190100
//remark:Asm output operands that are objects of an empty class
// A variable of an empty class has char storage in the generated C (to give
// it the C++ size of the class).  An asm output operand that names such a
// variable refers to that storage: GCC rejects a "+g" operand that refers to
// an object of size zero through a pointer, as other references to the
// variable do.

extern "C" int printf(const char *, ...);

struct S { operator int(); };
struct Z {};

int failures = 0;

void check(bool ok, const char *what) {
  if (!ok) {
    printf("FAIL: %s\n", what);
    ++failures;
  }
}

void by_value(Z z, const void *other) {
  __asm__("" : "+g,x"(z));
  check((const void *)&z != other, "parameter");
}

int main() {
  S s;
  Z z1, z2;
  Z a[3];
  __asm__("" : "+g,x"(s));
  __asm__("" : "+g"(z1), "=m"(z2));
  __asm__("" : "+g"(a));
  check(&z1 != &z2, "locals");
  check(&a[1] != &a[0], "array");
  by_value(z1, &z1);
  if (failures == 0) printf("PASS\n");
  return failures != 0;
}
