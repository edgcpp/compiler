//type:cppbe
//options_all:--c++20 --gnu_version 150200
//remark:Disambiguate hidden class-member cast types for GNU output
//filter:sed 's/[[:space:]]*$//'
//match_regex:static_cast<\s*struct\s+C\s*<\s*int\s*>\s*::\s*S\s*\*>\s*\(p\)
//match_regex:static_cast<\s*struct\s+C\s*<\s*int\s*>\s*::\s*S\s*&>\s*\(s\)
//match_regex:static_cast<\s*typename\s+C\s*<\s*int\s*>\s*::\s*P\s*>\s*\(p\)
//match_regex:static_cast<\s*int\s*&>\s*\(x\)
//match_regex:using\s+Later\s*=\s*C\s*<\s*int\s*>\s*::\s*R\s*;
//match_regex:static_cast<\s*typename\s+C\s*<\s*int\s*>\s*::\s*R\s*&>\s*\(x\)

template<class T> struct C {
  struct S {};
  static int S;
  using P = struct S*;
  using R = T&&;
};

// Concepts are regenerated from prototype instantiations.  The written
// class-key is needed because the static data member hides the tag S.
template<class T>
concept HiddenPointer = requires(T* p) {
  static_cast<struct C<int>::S*>(p);
};

template<class T>
concept HiddenReference = requires(T& s) {
  static_cast<struct C<int>::S&>(s);
};

// A visible alias still gets the GNU typename workaround.
template<class T>
concept AliasPointer = requires(T* p) {
  static_cast<C<int>::P>(p);
};

using S = struct C<int>::S;
static_assert(HiddenPointer<void>);
static_assert(HiddenReference<S>);
static_assert(AliasPointer<void>);

template<auto> struct Use {};

// Inside a template argument, the cast can use the collapsed type int&.
template<class T>
concept OmitAlias = requires(T& x) {
  typename Use<sizeof(static_cast<C<int>::R&>(x))>;
};

// This ordinary use must not inherit the cast's GNU typename workaround.
using Later = C<int>::R;
static_assert(OmitAlias<int>);

// A cast that emits the alias still needs the workaround.
template<class T>
concept PreserveAlias = requires(T& x) {
  static_cast<C<int>::R&>(x);
};
static_assert(PreserveAlias<int>);
