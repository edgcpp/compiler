//type:cp
//options:--g++:--clang
//remark:Generated code for calls of always_inline template instances
// The always_inline attribute is kept on a function template that isn't
// declared "inline" (see gh-717), but the instance tf<int> is not defined in
// this translation unit, so the generated code must not give it the
// attribute: gcc rejects a call of an always_inline function whose body is
// not available.
template <class T> __attribute__((always_inline)) T tf(T x) { return x + 1; }

int use(int x) { return tf(x); }

// In GNU mode, an explicit specialization doesn't get the attribute from the
// template (inline or not), as with GCC.  If the generated code gave it to
// the recursive f<int> and fi<int>, gcc would reject it.  (Clang does give
// it to them, and accepts this, but gcc rejects a recursive always_inline
// function, so this isn't tested in Clang mode.)
#ifndef __clang__
template <class T> __attribute__((always_inline)) int f(T);
template <> int f<int>(int x) { return x ? f(x - 1) + 1 : 0; }
template <class T> __attribute__((always_inline)) inline int fi(T);
template <> int fi<int>(int x) { return x ? fi(x - 1) + 1 : 0; }

int use2(int x) { return f(x) + fi(x); }
#endif /* __clang__ */
