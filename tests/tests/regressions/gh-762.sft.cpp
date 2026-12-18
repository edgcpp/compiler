//type:rp
//options:--c++20:--c++20 --g++ --gnu_version=150000:--c++20 --g++ --gnu_version=140000:--c++20 --clang_version 230100:--ms_c++20 --microsoft_version 1950
//remark: Lifetime of temporaries in a structured binding declaration
// Each line shows the order of events: g is a call of get, ~ and c are the
// destructions of temporaries of types T and C, a digit is the destruction of
// a binding object of type B<I>, e that of a container of type R, ; the end
// of the declaration's block (or a loop body), and ! the catching of an
// exception.  With CWG 2867, all temporaries are destroyed after the bindings
// are initialized (GCC 15 destroys the temporaries of each binding's
// initializer separately); GCC 14, Clang, and MSVC destroy those of the
// container's initializer before the bindings are initialized.  So does EDG
// for function-local static and thread_local declarations (unlike GCC 15),
// whose bindings are guarded separately: after a binding's initialization
// throws, only that binding is initialized on the next pass.  ce_test checks
// the order in constant evaluation.
extern "C" int printf(const char *, ...);
namespace std {
  using size_t = decltype(sizeof 0);
  template<class T> struct tuple_size;
  template<size_t I, class T> struct tuple_element;
}
int log_pos;
char log_buf[256];
void note(char c) { log_buf[log_pos++] = c; }
void flush(const char *what) {
  log_buf[log_pos] = 0; printf("%-14s %s\n", what, log_buf); log_pos = 0;
}
struct T { ~T() { note('~'); } };
struct C { ~C() { note('c'); } };
template<int I> struct B { ~B() { note('0' + I); } };
struct E {};
std::size_t throw_at = 1;

struct P {
  template<std::size_t I> int get() const { note('g'); return I; }
};
template<> struct std::tuple_size<P> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, P> { using type = int; };
template<> struct std::tuple_size<const P> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, const P> {
  using type = int;
};
P make(const T &) { return P{}; }

struct Q {
  template<std::size_t I> int get(const C & = C{}) const {
    note('g'); return I;
  }
};
template<> struct std::tuple_size<Q> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, Q> { using type = int; };
Q makeq(const T &) { return Q{}; }

struct R {
  ~R() { note('e'); }
  template<std::size_t I> B<I> get(const C & = C{}) const {
    note('g');
    if (I == throw_at) throw E{};
    return {};
  }
};
template<> struct std::tuple_size<R> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, R> { using type = B<I>; };
R maker(const T &) { return R{}; }

auto [n1, n2] = make(T{});
thread_local auto [t1, t2] = make(T{});
auto [q1, q2] = makeq(T{});

void block() { auto [x, y] = make(T{}); note(';'); }
void cref() { const auto &[x, y] = make(T{}); note(';'); }
void stat() { static auto [x, y] = make(T{}); note(';'); }
void tloc() { thread_local auto [x, y] = make(T{}); note(';'); }
void dflt() { auto [x, y] = makeq(T{}); note(';'); }
void sdflt() { static auto [x, y] = makeq(T{}); note(';'); }
void notemp() { auto [x, y] = Q{}; note(';'); }
template<class U> void tmpl() { auto [x, y] = make(U{}); note(';'); }
void thrw() { auto [x, y] = maker(T{}); note(';'); }
void thrw2() { auto [x, y] = R{}; note(';'); }
void sretry() { static auto [x, y] = maker(T{}); note(';'); }
void tretry() { thread_local auto [x, y] = maker(T{}); note(';'); }

struct It {
  int i;
  It &operator++() { ++i; return *this; }
  bool operator!=(const It &o) const { return i != o.i; }
};
struct W { W(const It &) {} ~W() { note('~'); } };
R operator*(W) { return R{}; }
struct Range {
  It begin() const { return {0}; }
  It end() const { return {2}; }
};
void rfor() { for (auto [x, y] : Range{}) note(';'); }

#if defined(__clang__) || defined(_MSC_VER) || \
    (defined(__GNUC__) && __GNUC__ < 15)
constexpr const char *ce_expected = "~gg;~gg;~gg;";
#else
constexpr const char *ce_expected = "gg~;gg~;gg~;";
#endif
struct Log {
  char buf[16] = {};
  int n = 0;
  constexpr void note(char c) { buf[n++] = c; }
};
struct CT { Log *log; constexpr ~CT() { log->note('~'); } };
struct CP {
  Log *log;
  template<std::size_t I> constexpr int get() const {
    log->note('g'); return I + 1;
  }
};
template<> struct std::tuple_size<CP> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, CP> { using type = int; };
constexpr CP cmake(const CT &t) { return CP{t.log}; }
struct CIt {
  Log *log; int i;
  constexpr CIt &operator++() { ++i; return *this; }
  constexpr bool operator!=(const CIt &o) const { return i != o.i; }
};
struct CW {
  Log *log;
  constexpr CW(const CIt &it) : log(it.log) {}
  constexpr ~CW() { log->note('~'); }
};
constexpr CP operator*(CW w) { return CP{w.log}; }
struct CRange {
  Log *log;
  constexpr CIt begin() const { return {log, 0}; }
  constexpr CIt end() const { return {log, 2}; }
};
constexpr bool eq(const char *a, const char *b) {
  for (; *a == *b; ++a, ++b) if (!*a) return true;
  return false;
}
constexpr bool ce_test() {
  Log log;
  int sum = 0;
  { auto [x, y] = cmake(CT{&log}); sum += x + y; log.note(';'); }
  for (auto [x, y] : CRange{&log}) { sum += x + y; log.note(';'); }
  return sum == 9 && eq(log.buf, ce_expected);
}
static_assert(ce_test());

int main() {
  flush("namespace");
  (void)t1; flush("thread_local");
  block(); flush("block");
  cref(); flush("const ref");
  stat(); flush("static");
  tloc(); flush("local tl");
  dflt(); flush("default arg");
  sdflt(); flush("static dflt");
  notemp(); flush("no temps");
  tmpl<T>(); flush("template");
  try { thrw(); } catch (E) { note('!'); }
  flush("throw");
  try { thrw2(); } catch (E) { note('!'); }
  flush("throw no temps");
  try { sretry(); } catch (E) { note('!'); }
  throw_at = 2;
  sretry(); flush("static retry");
  throw_at = 1;
  try { tretry(); } catch (E) { note('!'); }
  throw_at = 2;
  tretry(); flush("local tl retry");
  rfor(); flush("range for");
  throw_at = 1;
  try { rfor(); } catch (E) { note('!'); }
  flush("throw rfor");
}
