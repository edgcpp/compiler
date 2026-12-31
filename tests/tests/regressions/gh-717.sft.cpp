//type:fp
//options:--g++:--clang:--g++ --gnu_version=40600
//options_all:--il_display --no_il_lowering
//filter:edg-il-filter
//script:edg-first-stage-il
//remark:The always_inline attribute on a function not declared inline
// The attribute is kept (always_inline is TRUE) on a function that isn't
// declared "inline", as GCC and Clang do.  When emulating an earlier GCC
// than 4.7, the function is implicitly made inline.  The warnings given are
// tested in gh-717-diag.
//
// When such a function also has the noinline attribute (na, an, dna, dan),
// only one of the two is kept: the earlier one with GCC 4.7 or later, and
// noinline with Clang.  The other attribute's kind becomes "unrecognized".
// In GNU mode, as with GCC, an explicit specialization (ta<int>, tn<int>,
// ta0<int>, tia0<int>, tn0<int>) gets neither attribute from the primary
// template (the copies become "unrecognized").  Clang copies them.
void baz();

__attribute__((always_inline)) void ni() { baz(); }
__attribute__((always_inline)) static void sni() { baz(); }
__attribute__((always_inline)) void nd();
void nd() { baz(); }
__attribute__((always_inline)) inline void ii() { baz(); }
void n() { baz(); }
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
template <class T> __attribute__((always_inline)) void ta0() { baz(); }
template <> void ta0<int>() { baz(); }
template <class T> __attribute__((always_inline)) inline void tia0() { baz(); }
template <> void tia0<int>() { baz(); }
template <class T> __attribute__((noinline)) void tn0() { baz(); }
template <> void tn0<int>() { baz(); }
// All the dropped attributes become "unrecognized": those of several earlier
// declarations (daan, dnna), and those copied from the primary template
// (tnn<int>).  With GCC 4.7 or later, an explicit specialization keeps its own
// earlier attribute (tsn<int>).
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
  ni(); sni(); nd(); ii(); n(); na(); an(); dna(); dan(); ta<int>(); tn<int>();
  ts<int>(); ta0<int>(); tia0<int>(); tn0<int>(); daan(); dnna(); tnn<int>();
  tsn<int>();
}

/* @filter
file-scope routine[source_corresp/decl_position.seq]
  source_corresp/name, source_corresp/decl_position.seq,
  source_corresp/attributes, storage_class, is_inline, always_inline,
  never_inline
file-scope attribute
  kind, on_primary_declaration, position.seq
 */
