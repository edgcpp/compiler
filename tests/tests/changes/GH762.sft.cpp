//type:fp
//options:--c++20:--c++20 --g++ --gnu_version=150000:--c++20 --clang
//options_all:--il_display --no_il_lower
//filter:edg-il-filter
//script:edg-first-stage-il
//remark:IL representation of tuple-like structured binding initializations
//
// When the bindings of a tuple-like structured binding declaration are
// initialized as part of the container's dynamic initialization (CWG 2867),
// that initialization has includes_struct_binding_inits set, and the
// temporaries of the bindings' initializers are destroyed in its
// init_expr_lifetime (test 1).  In GNU mode (test 2), each binding's
// initialization has its own init_expr_lifetime, nested in the container's
// (shown in the object-lifetime entries).  In Clang mode (test 3), the
// container's temporaries are destroyed before the bindings are initialized,
// and the flag is not set.  A binding to a class member is shown for
// comparison: it has no initialization of its own.

namespace std {
  using size_t = decltype(sizeof 0);
  template<class T> struct tuple_size;
  template<size_t I, class T> struct tuple_element;
}
struct T { ~T(); };
struct C { ~C(); };
struct Q {
  template<std::size_t I> int get(const C & = C{}) const;
};
template<> struct std::tuple_size<Q> { static const int value = 2; };
template<std::size_t I> struct std::tuple_element<I, Q> { using type = int; };
Q makeq(const T &);
struct S { int a, b; };
S makes(const T &);

void f() {
  auto [x, y] = makeq(T{});
  auto [u, v] = makes(T{});
}

/* @filter
func-scope variable
  source_corresp/name, source_corresp/decl_position.seq, bindings, init_kind,
  dynamic
func-scope dynamic-init[variable]
  variable, includes_struct_binding_inits, kind, init_expr_lifetime,
  expression
func-scope dynamic-init[has_temporary_lifetime]
  destructor, lifetime, next_in_destruction_list, constant
func-scope object-lifetime[kind==olk_expr_temporary]
  entity, kind, destructions, parent_lifetime
 */
