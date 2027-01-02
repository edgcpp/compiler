//type:fp
//use_system_includes: true
//edg_header_pack: meta
//require:DO_IL_LOWERING 1

/*
std::meta::type_of of a nonstatic member function is a plain function type
(N5046 [dcl.fct]): the class is not part of it, but the cv-qualifiers, the
ref-qualifier, and the exception specification are.  So it compares equal to
the reflection of that function type, and the spliced type matches partial
specializations for function types.
*/

#include <meta>

using namespace std::meta;

struct M {
  int f(int, double);
  void g() const noexcept;
  void h() volatile &&;
  static int s(int);
  void d(int = 1);
  void e(this M &, int);
  virtual void v();
};

static_assert(type_of(^^M::f) == ^^int(int, double));
static_assert(type_of(^^M::g) == ^^void() const noexcept);
static_assert(type_of(^^M::h) == ^^void() volatile &&);
static_assert(type_of(^^M::s) == ^^int(int));
static_assert(type_of(^^M::d) == ^^void(int));
static_assert(type_of(^^M::e) == ^^void(M &, int));
static_assert(type_of(^^M::v) == ^^void());
static_assert(is_function_type(type_of(^^M::f)));

template <typename> struct Kind { static constexpr int value = 0; };
template <typename R, typename... A> struct Kind<R(A...)> {
  static constexpr int value = 1;
};
template <typename R, typename... A> struct Kind<R(A...) const noexcept> {
  static constexpr int value = 2;
};
template <typename R, typename... A> struct Kind<R(A...) volatile &&> {
  static constexpr int value = 3;
};

static_assert(Kind<typename[:type_of(^^M::f):]>::value == 1);
static_assert(Kind<typename[:type_of(^^M::g):]>::value == 2);
static_assert(Kind<typename[:type_of(^^M::h):]>::value == 3);

// The function type gives back the pointer-to-member type.
using F = [:type_of(^^M::f):];
using G = [:type_of(^^M::g):];
using PF = F M::*;
using PG = G M::*;
static_assert(dealias(^^PF) == ^^int (M::*)(int, double));
static_assert(dealias(^^PG) == ^^void (M::*)() const noexcept);

// The result does not depend on where type_of is evaluated.
consteval info type_of_g() { return type_of(^^M::g); }
constexpr info g_type = type_of_g();
static_assert(g_type == type_of(^^M::g));

// A nonstatic member function declared with a function typedef type.
using FnAlias = int(int) const;
struct M2 {
  FnAlias fa;
};
static_assert(type_of(^^M2::fa) == ^^int(int) const);

// The exception specification of an implicitly declared special member
// function is determined only when needed.  The type of such a function has
// it whether type_of is evaluated before or after that happens.
consteval info copy_assignment_of(info c) {
  for (info m : members_of(c, access_context::unchecked())) {
    if (is_copy_assignment(m)) return m;
  }
  return info{};
}
struct I1 { int n; };
struct I2 { int n; };
struct T {
  T &operator=(const T &);
};
struct I3 { T t; };
constexpr info i1_type = type_of(copy_assignment_of(^^I1));
static_assert(is_noexcept(i1_type));
static_assert(is_noexcept(i1_type));
static_assert(i1_type == ^^I1 &(const I1 &) noexcept);
static_assert(is_noexcept(copy_assignment_of(^^I1)));
static_assert(i1_type == type_of(copy_assignment_of(^^I1)));
static_assert(is_noexcept(copy_assignment_of(^^I2)));
static_assert(is_noexcept(type_of(copy_assignment_of(^^I2))));
constexpr info i3_type = type_of(copy_assignment_of(^^I3));
static_assert(!is_noexcept(i3_type));
static_assert(i3_type == ^^I3 &(const I3 &));
