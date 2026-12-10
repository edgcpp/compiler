//type:cppbe
//options_all:--c++17
//remark:Preserve the written destination type of a reference cast
//filter:sed 's/[[:space:]]*$//'
//match_regex:static_cast<\s*RVINT\s*>\(i\)
//match_regex:static_cast<\s*RR\s*&\s*>\(x\)
//match_regex:static_cast<\s*RR\s*&\s*>\(x\)\s*\+
//match_regex:static_cast<\s*decltype\(l\)\s*>\(l\)
//match_regex:static_cast<\s*decltype\(l\)\s*&&\s*>\(l\)
//match_regex:static_cast<\s*decltype\(l\)\s*&\s*>\(l\)
//match_regex:static_cast<\s*R\s*&\s*>\(l\)
//match_regex:static_cast<\s*R\s*&&\s*>\(l\)
//match_regex:static_cast<\s*Ref<\s*R\s*>\s*&\s*>\(l\)
//match_regex:const_cast<\s*decltype\(l\)\s*>\(cl\)
//match_regex:const_cast<\s*decltype\(l\)\s*&\s*>\(cl\)
//match_regex:const_cast<\s*R\s*&&\s*>\(cl\)
//match_regex:reinterpret_cast<\s*decltype\(l\)\s*>\(l\)
//match_regex:reinterpret_cast<\s*decltype\(l\)\s*&\s*>\(l\)
//match_regex:reinterpret_cast<\s*R\s*&&\s*>\(l\)
//match_regex:dynamic_cast<\s*decltype\(l\)\s*>\(l\)
//match_regex:dynamic_cast<\s*decltype\(l\)\s*&\s*>\(l\)
//match_regex:dynamic_cast<\s*decltype\(\((?:d|\(d\))\)\)\s*>\(b\)
//match_regex:dynamic_cast<\s*D\s*&\s*>\(b\)
//match_regex:dynamic_cast<\s*D\s*&&\s*>\(b\)
//match_regex:static_cast\s*<\s*R\s*&&\s*>\s*\(\s*t\s*\)
//match_regex:static_cast\s*<\s*(?:typename\s+)?X\s*<\s*int\s*>\s*::\s*R\s*&\s*>\s*\(\s*i\s*\)
//match_regex:static_cast<\s*int\s*&\s*>\(get\(\)\)
//match_regex:return static_cast<\s*int\s*&\s*>\(i\);
//match_regex:\(decltype\(l\)\s*&\)l
//match_regex:\(decltype\(l\)\s*&&\)l
//match_regex:\(R\s*&\)l
//match_regex:RVREF\s*&&\s*r1\s*=\s*1,\s*&\s*r2\b
//match_regex:LVREF\s*&&\s*r3\b
//match_regex:LVREF\s*&\s*r4\b
//match_regex:C<\s*RVREF\s*&&\s*>\s*c1\b
//match_regex:C<\s*RVREF\s*&\s*>\s*c2\b
//match_regex:C<\s*LVREF\s*&&\s*>\s*c3\b
//match_regex:C<\s*LVREF\s*&\s*>\s*c4\b
//match_regex:AR\s*&&\s*array_ref\b
//match_regex:decltype\(array_ref\)\s*&&\s*second_ref\b
//match_regex:int\s*&\s*escaped_ref\s*=\s*i\b
//match_regex:static_cast<\s*RR\s*&\s*>\(x\)\s*=\s*3
//match_regex:y\s*=\s*\(?static_cast<\s*RR\s*&\s*>\(x\)\s*=\s*4
//match_regex:decltype\(\(?static_cast<\s*RR\s*&\s*>\(x\)\)?\)\s*z\b
//match_regex:p\s*=\s*&\(?static_cast<\s*RR\s*&\s*>\(x\)
//match_regex:b\s*\?\s*static_cast<\s*RR\s*&\s*>\(x\)\s*:\s*y
//match_regex:->\s*int\s*&\s*\{\s*return static_cast<\s*R\s*&&\s*>\(x\);
//match_regex:return static_cast<\s*R\s*&\s*>\(v\);
//match_regex:return C<\s*R\s*&\s*>\s*\{\}
//match_regex:struct L \{.*\}; return C<\s*int\s*&\s*>\s*\{\}

using RVINT = int&&;
template<class T> using Ref = T&&;

int& through_rvalue_alias(int& x) {
  using RR = int&&;
  // The written & changes the result from int&& to int&.
  return static_cast<RR&>(x);
}

int load_through_reference_cast(int& x) {
  using RR = int&&;
  // The addition converts the cast result from an lvalue to a prvalue.
  return static_cast<RR&>(x) + 1;
}

void f(int i) {
  auto&& v1 = static_cast<RVINT>(i);
  auto&& l = [] {};
  auto&& v2 = static_cast<decltype(l)>(l);
  // These casts also exercise reference collapsing.  Keep the decltype
  // and the written reference operator in the generated C++.
  auto&& v3 = static_cast<decltype(l)&&>(l);
  auto& v4 = static_cast<decltype(l)&>(l);
  (void)v1;
  (void)v2;
  (void)v3;
  (void)v4;
}

void through_alias() {
  auto&& l = [] {};
  using R = decltype(l);
  // R& collapses to an lvalue reference.  The generated cast can use R
  // to refer to the closure type while retaining the written &.
  auto& r = static_cast<R&>(l);
  auto&& rr = static_cast<R&&>(l);
  auto& rt = static_cast<Ref<R>&>(l);
  (void)r;
  (void)rr;
  (void)rt;
}

int const_and_reinterpret() {
  auto&& l = [] { return 1; };
  const auto& cl = l;
  using R = decltype(l);
  // Exercise a type operator and reference collapsing for both cast forms.
  auto&& c1 = const_cast<decltype(l)>(cl);
  auto& c2 = const_cast<decltype(l)&>(cl);
  auto&& c3 = const_cast<R&&>(cl);
  auto&& r1 = reinterpret_cast<decltype(l)>(l);
  auto& r2 = reinterpret_cast<decltype(l)&>(l);
  auto&& r3 = reinterpret_cast<R&&>(l);
  return c1() + c2() + c3() + r1() + r2() + r3();
}

int dynamic_same_type() {
  auto&& l = [] { return 1; };
  // A same-type dynamic_cast can refer to the closure via decltype.
  // Calling the results requires the reconstructed type to be the closure.
  return dynamic_cast<decltype(l)>(l)() + dynamic_cast<decltype(l)&>(l)();
}

struct Base { virtual ~Base() = default; };
struct Derived : Base {};

void dynamic(Base& b, Derived& d) {
  using D = decltype((d));
  // D& and D&& both collapse to Derived&.  Preserve the written suffix.
  auto& d1 = dynamic_cast<decltype((d))>(b);
  auto& d2 = dynamic_cast<D&>(b);
  auto& d3 = dynamic_cast<D&&>(b);
  (void)d1;
  (void)d2;
  (void)d3;
}

template<class T> T& dependent_alias(T& t) {
  using R = T&;
  return static_cast<R&&>(t);
}

template int& dependent_alias(int&);

template<class T> using Lvalue = T&;

template<class T> auto rescan_alias(T& t)
    -> decltype(static_cast<Lvalue<T>&&>(t)) {
  return t;
}

int& instantiate_rescanned_alias(int& i) {
  return rescan_alias(i);
}

template<class T> struct X {
  using R = T&;
};

template<class T> int& member_alias(int& i) {
  return static_cast<typename X<int>::R&>(i);
}

struct LateAlias {
  static int& get();
  // The alias is visible here in the source, but the generator has yet to
  // emit it.  The generated cast can use the collapsed type int&.
  static void f(int& = static_cast<R&>(get()));
  using R = int&&;
};

auto make_owner() {
  struct Local { int&& m; };
  static int x;
  return Local{static_cast<int&&>(x)};
}

using Escaped = decltype(make_owner());

int& escaped_operand(int& i) {
  // The member is reachable through Escaped in the source.  The IL's
  // operand refers to the block-local class, so emit the collapsed int&.
  return static_cast<decltype(Escaped::m)&>(i);
}

int& escaped_declaration(int& i) {
  decltype(Escaped::m)& escaped_ref = i;
  return escaped_ref;
}

int c_style_and_functional() {
  auto&& l = [] { return 1; };
  using L = decltype((l));
  using R = decltype(l);
  // Recompiling these calls requires each cast to yield the closure type.
  auto&& c = (decltype(l))l;
  auto& cr = (decltype(l)&)l;
  auto&& rr = (decltype(l)&&)l;
  auto& a = (R&)l;
  // L already denotes the complete reference type for both functional casts.
  auto& p = L(l);
  auto& b = L{l};
  return c() + cr() + rr() + a() + p() + b();
}

template<class T, class U> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
template<class T> struct C {};

void declarations_and_template_arguments(int& x) {
  using RVREF = int&&;
  using LVREF = int&;
  RVREF &&r1 = 1, &r2 = x;
  LVREF &&r3 = x;
  LVREF &r4 = x;
  // c2, c3, and c4 use the same specialization with different spellings.
  C<RVREF&&> c1;
  C<RVREF&> c2;
  C<LVREF&&> c3;
  C<LVREF&> c4;
  static_assert(same<decltype(c2), decltype(c3)>);
  static_assert(same<decltype(c2), decltype(c4)>);
  static_assert(!same<decltype(c1), decltype(c2)>);
  (void)r1; (void)r2; (void)r3; (void)r4;
  (void)c1; (void)c2; (void)c3; (void)c4;
}

void array_references(int (&a)[2]) {
  using AR = int(&)[2];
  AR&& array_ref = a;
  decltype(array_ref)&& second_ref = a;
  (void)array_ref;
  (void)second_ref;
}

int& cast_result_reuse(int& x, bool b) {
  using RR = int&&;
  // Other expressions take their type from the cast.  The cast itself
  // keeps its spelling wherever it appears.
  static_cast<RR&>(x) = 3;
  auto& y = (static_cast<RR&>(x) = 4);
  decltype(static_cast<RR&>(x)) z = x;
  static_assert(same<decltype(z), int&>);
  int* p = &static_cast<RR&>(x);
  *p = 5;
  auto& c = b ? static_cast<RR&>(x) : y;
  (void)c;
  return z;
}

auto cast_in_lambda(int& x) {
  using R = int&;
  return [&]() -> int& { return static_cast<R&&>(x); };
}

inline int& inline_cast(int& x) {
  using R = int&;
  return static_cast<R&&>(x);
}

int& call_inline_cast(int& i) {
  return inline_cast(i);
}

struct Member {
  using R = int&&;
  int v;
  int& get();
};

// The class-scope alias is visible in an out-of-line member definition.
int& Member::get() {
  return static_cast<R&>(v);
}

// A specialization named with a local alias is also used outside the
// function.  The local class alias cannot be emitted in the generated
// function, so its specialization uses the collapsed type.
auto local_alias_spec() { using R = int&&; return C<R&>{}; }
auto local_class_spec() { struct L { using R = int&&; }; return C<L::R&>{}; }
static_assert(same<decltype(local_alias_spec()), C<int&>>);
static_assert(same<decltype(local_class_spec()), C<int&>>);
struct Holder {
  decltype(local_alias_spec()) a;
  decltype(local_class_spec()) b;
};
C<int&> later = local_class_spec();
