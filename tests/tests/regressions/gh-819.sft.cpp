//type:rp
//options_all:--exceptions
//options:--c++11 --g++ --gnu_version=150000:--c++20 --g++ --gnu_version=150000:--c++17 --clang_version 210000
//remark:A static initialized by a statement expression has one guard variable
// The class result of a GNU statement expression that initializes a local
// static variable was lowered as a second initialization of the variable, with
// a guard variable of its own.  In a function that might exist in multiple
// copies, the two guard variables had the same name, and the generated C did
// not compile.  Each failing check prints its line number.
extern "C" int printf(const char *, ...);

int fails;
void check(int value, int expected, int line) {
  if (value != expected) {
    printf("check on line %d failed: %d instead of %d\n", line, value,
           expected);
    ++fails;
  }
}
#define CHECK(value, expected) check(value, expected, __LINE__)

int evaluations;    // Number of evaluations of the statement expression.
int constructions;  // Number of constructor calls.
void h() { ++evaluations; }

struct S {
  int v;
  S(int i) : v(i) { ++constructions; }
  S(const S &s) : v(s.v) { ++constructions; }
  S(const volatile S &s) : v(s.v) { ++constructions; }
  ~S() { v = -1; }
};
S g(3);
bool yes = true;

inline int inline_function() {
  static S s = ({ h(); S(3); });
  return s.v;
}
inline int inline_direct() {
  static const S s(({ h(); g; }));
  return s.v;
}
inline int inline_nested() {
  static S s = ({ ({ h(); S(3); }); });
  return s.v;
}
template<class T> int function_template() {
  static T s = ({ h(); T t(3); t; });
  return s.v;
}
struct M {
  int member() {
    static S s = ({ h(); S(3); });
    return s.v;
  }
};
int function() {
  static S s = ({ h(); S(3); });
  return s.v;
}
int lambda() {
  return [] { static S s = ({ h(); S(3); }); return s.v; }();
}

// The operands of "?" are constructed directly in the variable, which has side
// effects of its own if it is volatile.
int conditional() {
  static S s = ({ h(); yes ? g : S(9); });
  return s.v;
}
int volatile_conditional() {
  static volatile S s = ({ h(); yes ? g : S(9); });
  return s.v;
}

// Each function evaluates the initializer once.
#define TEST(call)                                                           \
  do {                                                                       \
    evaluations = 0;                                                         \
    CHECK(call, 3);                                                          \
    CHECK(call, 3);                                                          \
    CHECK(evaluations, 1);                                                   \
  } while (0)

// If the initialization exits by a throw, it is done again by the next call,
// including the constructor call that had already been completed.
int throws = 1;
struct T {
  ~T() noexcept(false) { if (throws-- > 0) throw 1; }
};
int retry() {
  static S s = ({ T t; h(); S(3); });
  return s.v;
}
void test_retry() {
  bool caught = false;
  evaluations = constructions = 0;
  try { retry(); } catch (int) { caught = true; }
  CHECK(caught, true);
  CHECK(retry(), 3);
  CHECK(retry(), 3);
  CHECK(evaluations, 2);
  CHECK(constructions, 2);
}

// A constant result was made the static initializer of the temporary that the
// reference is bound to, and was then lost.
struct C {
  int v;
  constexpr C(int i) : v(i) {}
  constexpr C(const C &c) : v(c.v) {}
};
constexpr C gc(3);
int constant_reference() {
  static const C &r = ({ h(); C(3); });
  return r.v;
}
inline int constant_copy_reference() {
  static const C &r = ({ h(); gc; });
  return r.v;
}
inline int constant() {
  static C c = ({ h(); C(3); });
  return c.v;
}

int main() {
  TEST(inline_function());
  TEST(inline_direct());
  TEST(inline_nested());
  TEST(function_template<S>());
  TEST(M().member());
  TEST(function());
  TEST(lambda());
  TEST(conditional());
  TEST(volatile_conditional());
  TEST(constant_reference());
  TEST(constant_copy_reference());
  TEST(constant());
  test_retry();
  return fails;
}
