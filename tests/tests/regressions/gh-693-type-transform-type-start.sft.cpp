//type:fp
//options:--c++20:--c++20 --g++ --gnu_version=150000
//remark:Type-transforming builtin at the start of a parameter or operand
// The name of a type-transforming builtin (e.g., __remove_pointer) was not
// recognized as the start of a type when deciding whether a parenthesized
// list is a parameter list, whether the operand of sizeof is a type, and
// whether a parenthesized type is a cast, nor at the start of an expression
// (a functional-notation type conversion).
template <class A, class B> constexpr bool same = false;
template <class A> constexpr bool same<A, A> = true;

void f1(__remove_pointer(int *));
static_assert(same<decltype(f1), void(int)>);
void f2(__remove_pointer(int *) &&, __add_pointer(int));
static_assert(same<decltype(f2), void(int &&, int *)>);
void f3(__decay(int[3]) p);
static_assert(same<decltype(f3), void(int *)>);
int f4(__remove_pointer(int *)());
static_assert(same<decltype(f4), int(int (*)())>);

struct N {
  N(__remove_pointer(int *), int);
};
N n(1, 2);

template <class T> struct S {
  S(__remove_pointer(T *), T) {}
};
S s(0, 0);
static_assert(same<decltype(s), S<int>>);

template <class T> struct L {
  L(__add_lvalue_reference(T) &&, T);
};
int i;
L l(i, i);
static_assert(same<decltype(l), L<int>>);

template <class T> void g(__remove_pointer(T *), T);
void use_g() { g(1, 2); }

int h() {
  void f5(__remove_pointer(int *) &&);
  static_assert(same<decltype(f5), void(int &&)>);
  __remove_pointer(int *)(x);
  x = 1;
  return x;
}

static_assert(sizeof(__remove_pointer(char *)) == 1);
long b = 3;
int c = (__remove_pointer(int *))b;
int d = __remove_pointer(int *)(3);
int e(__remove_pointer(int *)(3));
static_assert(same<decltype(e), int>);

struct T { T(int); };
void k() {
  __remove_pointer(T *){1};  // Expression statements, not declarations.
  __remove_pointer(T *)(1);
}
