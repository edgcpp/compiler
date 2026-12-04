//type:rp
//options:--c++20 --g++ --gnu_version=150000:--c++23 --g++ --gnu_version=120000:--ms_c++20 --microsoft_version 1950
//remark:[GH #663] is_pointer_interconvertible_with_class per [meta.member].
// std::is_pointer_interconvertible_with_class(m) ([meta.member]) is true if
// and only if the class S is a standard-layout type, m is a non-null pointer
// to a data member, and each object of type S is pointer-interconvertible
// ([basic.compound]) with its subobject s.*m: s.*m is the first non-static
// data member of S, or any member of S if S is a union (looking through
// anonymous unions and structs), and so has the same address.  The Microsoft
// builtin follows that.  The GNU builtin follows g++, which treats any union
// as if it were standard-layout, and checks that a member of the type of s.*m
// is pointer-interconvertible with the object and that s.*m is at offset
// zero.  Each case is checked with the builtin folded directly, evaluated
// through a constexpr function, and evaluated at run time with a pointer to
// member known only then.  Previously the result was true for any member at
// offset zero, such as an empty [[no_unique_address]] member that is not the
// first member or a member that shares its address, and a union that is not
// standard-layout (its members have different access) gave true when folded
// directly but false otherwise.  Each failing check prints its line number.
extern "C" int printf(const char *, ...);
int fails;
void check_(bool b, int line, const char *how) {
  if (!b) {
    printf("check on line %d failed (%s)\n", line, how);
    ++fails;
  }
}

#ifdef _MSC_VER
#define PIC(S, pm) __is_pointer_interconvertible_with_class(S, pm)
// The expected result under the standard rules.
#define GNU_OR_STD(gnu, std) std
#else
#define PIC(S, pm) __builtin_is_pointer_interconvertible_with_class(pm)
// The expected result under the g++ rules.
#define GNU_OR_STD(gnu, std) gnu
#endif

template <class S, class T> constexpr bool pic(T S::*pm) {
  return PIC(S, pm);
}

// Check is_pointer_interconvertible_with_class(&S::m), where the member has
// type T: the result is expected when the pointer to member is a constant,
// and run_time_expected when it is known only at run time.
#define check2(S, T, m, expected, run_time_expected)                       \
  {                                                                        \
    constexpr T S::*pm = static_cast<T S::*>(&S::m);                       \
    constexpr bool folded = PIC(S, static_cast<T S::*>(&S::m));            \
    constexpr bool interpreted = pic(pm);                                  \
    T S::*volatile v = pm;                                                 \
    T S::*run_time = v;                                                    \
    check_(folded == (expected), __LINE__, "folded");                      \
    check_(interpreted == (expected), __LINE__, "constexpr");              \
    check_(PIC(S, run_time) == (run_time_expected), __LINE__, "run time"); \
  }
#define check(S, T, m, expected) check2(S, T, m, expected, expected)

struct D {};
struct E {};
// Empty [[no_unique_address]] members share the address of the next member.
struct M { D d [[no_unique_address]]; E e [[no_unique_address]]; int f; };
struct N { int x; D d [[no_unique_address]]; };
struct P { E e [[no_unique_address]]; int x; };
// Members with different access: not standard-layout, even for a union.
union Z { int a; private: int b; public: int d; };
union U { int a; double b; long long c; };
struct B { int b; double b2; };
struct F : B, D, E {};
struct V { union { int a; long b; }; int c; };
// Anonymous structs (an extension).
struct W { struct { int a; long b; }; int c; };
struct W2 { int x; struct { int a; }; };
union X { int a; struct { short b; long c; }; long long d; };
struct NS { int x; private: int y; };
union Y { int a; struct { short b; long c; NS z; }; long long d; };
// c is at offset zero, but only e is pointer-interconvertible with the
// anonymous struct.  At run time, &X3::c cannot be told from &X3::a.
union X3 { int a; struct { E e [[no_unique_address]]; int c; }; };
union X4 { int a; struct { int p; int q; }; };
// An unnamed bit-field is not a member, but x is not at offset zero.
struct UB { int : 3; int x; };
// Here x is at offset zero; g++ does not treat it as the first member.
struct UB0 { int : 0; int x; };
union UU { int : 3; int a; };

int main() {
  check(M, D, d, true);
  check(M, E, e, false);  // Previously true.
  check(M, int, f, false);  // Previously true.
  check(N, int, x, true);
  check(N, D, d, false);  // Previously true.
  check(P, E, e, true);
  check(P, int, x, false);  // Previously true.
  // Previously true only when folded.
  check(Z, int, a, GNU_OR_STD(true, false));
  check(Z, int, d, GNU_OR_STD(true, false));
  check(U, int, a, true);
  check(U, double, b, true);
  check(U, long long, c, true);
  check(B, int, b, true);
  check(B, double, b2, false);
  check(F, int, b, true);
  check(F, double, b2, false);
  check(V, int, a, true);
  check(V, long, b, true);
  check(V, int, c, false);
  check(W, int, a, true);
  check(W, long, b, false);
  check(W, int, c, false);
  check(W2, int, x, true);
  check(W2, int, a, false);  // Previously true unless at run time.
  check(X, int, a, true);
  check(X, short, b, true);
  check(X, long, c, false);
  check(X, long long, d, true);
  check(Y, int, a, GNU_OR_STD(true, false));  // Previously true only when
                                              // folded.
  check(Y, short, b, false);
  check(Y, long long, d, GNU_OR_STD(true, false));  // Likewise.
  check(X3, int, a, true);
  check2(X3, int, c, GNU_OR_STD(true, false), true);  // MS: previously
                                                      // true when folded.
  check(X4, int, p, true);
  check(X4, int, q, false);
  check(UB, int, x, false);
  check(UB0, int, x, GNU_OR_STD(false, true));  // GNU: previously true.
  check(UU, int, a, true);
  {
    int U::*volatile v = nullptr;
    int U::*run_time = v;
    constexpr int U::*null_pm = nullptr;
    check_(!PIC(U, null_pm), __LINE__, "folded");
    check_(!pic(null_pm), __LINE__, "constexpr");
    check_(!PIC(U, run_time), __LINE__, "run time");
  }
  return fails;
}
