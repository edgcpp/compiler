//type:rp
//options:--c++11:--c++17 --g++ --gnu_version=150000:--c++20 --clang --clang_version=190100

// Lifetime-extended temporaries that hold a pointer or a pointer to member.
// When a function that takes the address of such a temporary was lowered
// before the initializers of the namespace-scope variables, those
// initializers designated another copy of the temporary.  There are no
// templates or inline functions here because they affect the order.

int errors;

#define CHECK(cond) do { if (!(cond)) ++errors; } while (0)

struct S {
  int v;
  int f();
};
int S::f() { return v; }

int other;
int &&r = 42;
int *&&pr = &r;
int S::*&&mr = &S::v;
int (S::*&&fr)() = &S::f;
int *id(int *p) { return p; }

int **pp = &pr;
int *const *cpp = &pr;
int S::**mp = &mr;
int (S::**fp)() = &fr;
int *dynamic_init = id(&r);
struct A { int n; int *p; int **pp; int S::**mp; };
A mixed_init = { *id(&r), &r, &pr, &mr };

int is_r(int *p = &r) { return p == &r; }

int main() {
  CHECK(pp == &pr && cpp == &pr && mp == &mr && fp == &fr);
  CHECK(dynamic_init == &r && is_r() && is_r(*pp));
  CHECK(mixed_init.p == &r && mixed_init.pp == &pr && mixed_init.mp == &mr);
  static int *&&local = &r;
  static int **localp = &local;
  CHECK(localp == &local && *localp == &r);

  pr = &other;
  mr = nullptr;
  fr = nullptr;
  local = &other;
  CHECK(*pp == &other && *cpp == &other && *mixed_init.pp == &other);
  CHECK(*mp == nullptr && *mixed_init.mp == nullptr && *fp == nullptr);
  CHECK(*localp == &other);
  return errors != 0;
}
