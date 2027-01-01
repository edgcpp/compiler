//type:rp
//options:--c++14 --g++ --gnu_version=150000:--c++17 --g++ --gnu_version=150000:--c++14 --clang_version 210000:--c++20 --clang_version 210000
//remark:A class result of a GNU statement expression that is a constant
// If the copy of the result of a statement expression can be folded to a
// constant, but the statement expression as a whole cannot (here because it
// calls "h"), the lowering and the C++-generating back end aborted.  A result
// that is copied with a constexpr constructor is such a constant, even if the
// move constructor is not constexpr.  Each failing check prints its line
// number.
extern "C" int printf(const char *, ...);

int calls, fails;
void h() { ++calls; }

void check(int value, int expected, int expected_calls, int line) {
  if (value != expected || calls != expected_calls) {
    printf("check on line %d failed: value %d, %d calls\n", line, value,
           calls);
    ++fails;
  }
  calls = 0;
}
#define CHECK(value, expected, expected_calls)                               \
  check(value, expected, expected_calls, __LINE__)

struct C {
  int v;
  constexpr C(int i) : v(i) {}
  constexpr C(const C &c) : v(c.v) {}
};
constexpr C gc(5);

struct E {
  int v;
  constexpr E() : v(1) {}
  constexpr E(const E &) : v(7) {}  // Does not read the source.
  E(E &&e) : v(e.v) {}
};
E ge;

struct A { C c; };
struct M {
  C c1, c2;
  M() : c1(({ gc; })), c2(({ h(); gc; })) {}
};

int argument(C c) { return c.v; }
C result1() { return ({ gc; }); }
C result2() { return ({ h(); gc; }); }

void variables() {
  C c1 = ({ gc; });
  CHECK(c1.v, 5, 0);
  C c2 = ({ h(); gc; });
  CHECK(c2.v, 5, 1);
  C c3 = ({ h(); C(3); });
  CHECK(c3.v, 3, 1);
  C c4(({ gc; }));
  CHECK(c4.v, 5, 0);
  C c5{({ h(); gc; })};
  CHECK(c5.v, 5, 1);
  E e1 = ({ ge; });
  CHECK(e1.v, 7, 0);
  E e2 = ({ h(); ge; });
  CHECK(e2.v, 7, 1);
}

void contexts(bool b) {
  const C &r1 = ({ gc; });
  CHECK(r1.v, 5, 0);
  const C &r2 = ({ h(); C(3); });
  CHECK(r2.v, 3, 1);
  C a1[2] = { ({ gc; }), ({ h(); gc; }) };
  CHECK(a1[0].v + a1[1].v, 10, 1);
  A a2 = { ({ gc; }) };
  CHECK(a2.c.v, 5, 0);
  CHECK(argument(({ gc; })), 5, 0);
  CHECK(argument(({ h(); C(3); })), 3, 1);
  CHECK(({ gc; }).v, 5, 0);
  CHECK(({ h(); gc; }).v, 5, 1);
  CHECK((b ? ({ h(); gc; }) : ({ C(3); })).v, 5, 1);
  C *p = new C(({ h(); gc; }));
  CHECK(p->v, 5, 1);
  delete p;
  ({ h(); gc; });
  CHECK(0, 0, 1);
  CHECK(result1().v, 5, 0);
  CHECK(result2().v, 5, 1);
  M m;
  CHECK(m.c1.v + m.c2.v, 10, 1);
}

int main() {
  variables();
  contexts(true);
  return fails;
}
