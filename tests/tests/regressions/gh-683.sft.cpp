//type:fn
//remark:Reuse of cached constraint satisfaction results in overload resolution
//options_all:--c++20
//options:--gnu_version 150200:--clang_version 220100

template<class T> concept Small = sizeof(T) <= 4;
template<class T> concept Big = sizeof(T) > 4;

struct L { char c[8]; };
struct M { char c[3]; };

// The checks of Small<L> and Big<M> fail while the other candidate is
// chosen.  The cached failures are used by the calls that follow.
template<Small T> constexpr int f(T) { return 1; }
template<Big T> constexpr int f(T) { return 2; }
static_assert(f(L{}) == 2);
static_assert(f(L{}) == 2);
static_assert(f(M{}) == 1);
static_assert(f(M{}) == 1);

template<class T> requires Small<T> || Small<T[2]> constexpr int k(T) {
  return 1;
}
constexpr int k(...) { return 2; }
static_assert(k(L{}) == 2);
static_assert(k(L{}) == 2);

// No candidate is viable: each error explains why Small<L> is not satisfied.
template<Small T> int g(T);
int b1 = g(L{});  // Error.
int b2 = g(L{});  // Error.

// A failure that is not subject to SFINAE is diagnosed even though the
// check occurs during overload resolution.
template<class T> concept HasValue = T::value;
struct N { static constexpr int value = 1; };
template<HasValue T> constexpr int h(T) { return 1; }
constexpr int h(...) { return 2; }
int c = h(N{});  // Error.

// The results for a member template of different specializations differ.
template<int N> struct W {
  template<class T> requires (sizeof(T) > N) static constexpr int f(T) {
    return 1;
  }
  static constexpr int f(...) { return 2; }
};
static_assert(W<1>::f(short{}) == 1);
static_assert(W<2>::f(short{}) == 2);
static_assert(W<1>::f(short{}) == 1);
static_assert(W<2>::f(short{}) == 2);

// A trailing requires clause and a constrained "auto" parameter.
template<class T> constexpr int t(T) requires Small<T> { return 1; }
constexpr int t(...) { return 2; }
static_assert(t(L{}) == 2);
static_assert(t(L{}) == 2);
static_assert(t(M{}) == 1);
static_assert(t(M{}) == 1);
constexpr int a(Small auto) { return 1; }
constexpr int a(...) { return 2; }
static_assert(a(L{}) == 2);
static_assert(a(L{}) == 2);
static_assert(a(M{}) == 1);
static_assert(a(M{}) == 1);

// Argument lists that divide the same arguments differently among packs.
template<class...> struct Lst {};
template<class... A, class... B> requires (sizeof...(A) == 1)
constexpr int p(Lst<A...>, Lst<B...>) { return 1; }
constexpr int p(...) { return 2; }
static_assert(p(Lst<int>{}, Lst<int, int>{}) == 1);
static_assert(p(Lst<int, int>{}, Lst<int>{}) == 2);

// The error for a failure that is not subject to SFINAE has the notes for
// the cached failure of the other operand of the disjunction.
struct P { static constexpr bool value = false; };
struct Q { static constexpr int value = 1; };
template<class T, class U> requires Small<T> || HasValue<U>
constexpr int d(T, U) { return 1; }
constexpr int d(...) { return 2; }
static_assert(d(L{}, P{}) == 2);
int e = d(L{}, Q{});  // Error.

// The same, for a constraint whose evaluation fails: the error also has the
// interpreter's note explaining the failure.
template<class T> concept IsTrue = T::test();
struct R { static constexpr bool test() { return false; } };
struct S { static bool test(); };
template<class T, class U> requires Small<T> || IsTrue<U>
constexpr int u(T, U) { return 1; }
constexpr int u(...) { return 2; }
static_assert(u(L{}, R{}) == 2);
int v = u(L{}, S{});  // Error.

// The instantiation of Helper<int> during the check of the constraints of
// r<int> checks them again, before Helper<int>::type is declared.  The two
// checks have different results, so the program is ill-formed, no diagnostic
// required ([temp.constr.atomic]), but the nested check must neither use nor
// record a result for the check in progress.
template<class T> concept True = true;
template<class T> struct Helper;
template<class T> requires True<typename Helper<T>::type>
constexpr int r(T) { return 1; }
constexpr char r(...) { return 2; }
template<class T> struct Helper {
  template<class U> static constexpr auto test(int) -> decltype(&r<U>);
  template<class U> static constexpr char test(...);
  using A = decltype(test<T>(0));
  using type = int;
};
int w1 = sizeof(r(0));
int w2 = sizeof(Helper<int>::A);
int w3 = sizeof(r(0));
