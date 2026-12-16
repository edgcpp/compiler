//type:fp
//options:--g++:--clang:--g++ --gnu_version=40600
//remark:Warning for the always_inline attribute without inline
// When emulating GCC 4.7 or later, a function with the always_inline
// attribute that isn't declared "inline" gets a warning, as with GCC (the
// attribute is kept; see gh-717).  Clang gives no warning, and earlier GCC
// versions implicitly made the function inline.  The warning is given only
// when the attribute is on the definition (GCC also warns for nd and dan).
//
// With GCC 4.7 or later, combining it with the noinline attribute (na, an,
// dna, dan) gives a warning that the later attribute conflicts with the
// earlier one (and it is ignored), as with GCC.  Clang gives no warning.
// There is no such warning for an explicit specialization (ta<int>, tn<int>),
// which doesn't get the attribute from the primary template (in GNU mode),
// but there is one for a conflict between its own attributes (ts<int>).
void baz();

__attribute__((always_inline)) void ni() { baz(); }
__attribute__((always_inline)) static void sni() { baz(); }
__attribute__((always_inline)) void nd();
void nd() { baz(); }
__attribute__((always_inline)) inline void ii() { baz(); }
__attribute__((noinline, always_inline)) void na() { baz(); }
__attribute__((always_inline, noinline)) void an() { baz(); }
__attribute__((noinline)) void dna();
__attribute__((always_inline)) void dna() { baz(); }
__attribute__((always_inline)) void dan();
__attribute__((noinline)) void dan() { baz(); }
template <class T> __attribute__((always_inline)) void ta() { baz(); }
template <> __attribute__((noinline)) void ta<int>() { baz(); }
template <class T> __attribute__((noinline)) void tn() { baz(); }
template <> __attribute__((always_inline)) void tn<int>() { baz(); }
template <class T> void ts();
template <> __attribute__((noinline, always_inline)) void ts<int>() { baz(); }
// The same holds with several earlier declarations (daan, dnna) or several
// declarations of the template with the attribute (tnn<int>).  A conflict
// with an earlier attribute of an explicit specialization's own gives a
// warning (tsn<int>), as with GCC.
__attribute__((always_inline)) void daan();
__attribute__((always_inline)) void daan();
__attribute__((noinline)) void daan() { baz(); }
__attribute__((noinline)) void dnna();
__attribute__((noinline)) void dnna();
__attribute__((always_inline)) void dnna() { baz(); }
template <class T> __attribute__((noinline)) void tnn();
template <class T> __attribute__((noinline)) void tnn();
template <> __attribute__((always_inline)) void tnn<int>() { baz(); }
template <class T> __attribute__((noinline)) void tsn();
template <> __attribute__((noinline)) void tsn<int>();
template <> __attribute__((always_inline)) void tsn<int>() { baz(); }

void bar() {
  ni(); sni(); nd(); ii(); na(); an(); dna(); dan(); ta<int>(); tn<int>();
  ts<int>(); daan(); dnna(); tnn<int>(); tsn<int>();
}
