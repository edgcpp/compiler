//type:rp
//options:--c++17 --clang:--c++17 --g++:--c++17:--ms_c++17 --microsoft

// Before the fix for GH #619, the C++-generating back end failed an assertion
// when a compound literal used as a temporary invoked a constructor.  Check
// variable initialization as in EDGcpfe/19463, assignment with a defaulted
// constructor argument, member access on a temporary built by an
// initializer-list constructor, and assignment from an empty compound
// literal.  Also check constant expressions with nonempty and empty braces,
// and compound literals used as function arguments, reference initializers,
// conditional operands, and nested constructor arguments, as well as
// constructors with reference parameters, arguments containing a comma
// operator, temporaries with nontrivial destructors, and an empty initializer
// list.
// Clang and GNU emulation exercise compound literals.  Microsoft emulation
// and plain C++17 exercise the equivalent standard list-initialization.

#include <initializer_list>

#if defined(__GNUC__) || defined(__clang__)
#define LITERAL_TYPE(T) (T)
#else
#define LITERAL_TYPE(T) T
#endif

struct S {
  int value;
  S() = default;
  S(int x, int y, int z = 1) : value(x + y + z) {}
};

S initialized = LITERAL_TYPE(S){1, 2};

struct List {
  int sum;
  List(std::initializer_list<int> values) : sum(0) {
    for (int value : values) sum += value;
  }
};

struct Constant {
  int value;
  constexpr Constant(int n = 0) : value(n) {}
};

constexpr Constant constant = LITERAL_TYPE(Constant){42};
constexpr Constant empty_constant = LITERAL_TYPE(Constant){};
static_assert(constant.value == 42);
static_assert(empty_constant.value == 0);

struct Pair {
  S first;
  int second;
  Pair(S s, int n) : first(s), second(n) {}
};

struct Ref {
  int &target;
  Ref(int &n) : target(n) {}
};

int destroyed = 0;

struct Counted {
  int value;
  Counted(int a, int b) : value(a * b) {}
  ~Counted() { ++destroyed; }
};

int take(S s) { return s.value; }

int take_ref(const S &s) { return s.value; }

int main() {
  int n = 2;
  using IntList = std::initializer_list<int>;
  IntList values = LITERAL_TYPE(IntList){n, 3};
  if (values.size() != 2 || values.begin()[0] != 2 ||
      values.begin()[1] != 3) return 13;
  if (LITERAL_TYPE(IntList){n, 3}.size() != 2) return 14;
  if (take(LITERAL_TYPE(S){1, 2}) != 4) return 2;
  if (take_ref(LITERAL_TYPE(S){1, 2, 3}) != 6) return 3;
  const S &r = LITERAL_TYPE(S){2, 3};
  if (r.value != 6) return 4;
  S c = n > 1 ? LITERAL_TYPE(S){1, 1} : LITERAL_TYPE(S){2, 2};
  if (c.value != 3) return 5;
  if (LITERAL_TYPE(S){(n++, 4), 5}.value != 10 || n != 3) return 6;
  Pair p = LITERAL_TYPE(Pair){LITERAL_TYPE(S){1, 2}, 3};
  if (p.first.value != 4 || p.second != 3) return 7;
  LITERAL_TYPE(Ref){n}.target = 5;
  if (n != 5) return 8;
  if (LITERAL_TYPE(Counted){2, 3}.value != 6) return 9;
  if (destroyed != 1) return 10;
  if (LITERAL_TYPE(List){}.sum != 0) return 11;
  if (LITERAL_TYPE(Constant){n}.value != 5) return 12;
  if (initialized.value != 4) return 1;
  S s{1, 1};
  s = LITERAL_TYPE(S){s.value, 3};
  if (s.value != 7 || LITERAL_TYPE(List){s.value, 2}.sum != 9) return 1;
  s = LITERAL_TYPE(S){};
  return s.value == 0 ? 0 : 1;
}
