//type:fn
//options:--c++17 --g++ --gnu_version=150000
//remark: Nested includes and reread source lines with files read into memory

// Source files are read into memory when opened and closed right away.
// This file includes itself 10 levels deep (more than the number of files
// that are kept open when files are read as streams).  Each level declares
// a variable after the nested #include, which checks that reading resumes
// at the right place in each file, and defines two function templates whose
// errors are diagnosed when they are instantiated at the end of the primary
// file; the source lines shown in those diagnostics are reread from the
// file at the positions recorded while it was read.

#ifndef GH_645_CAT
#define GH_645_CAT2(a, b) a##b
#define GH_645_CAT(a, b) GH_645_CAT2(a, b)
#endif

template<class T> int GH_645_CAT(f, __INCLUDE_LEVEL__)(T t) {
  return t.member;  // Error when instantiated.
}
#if __INCLUDE_LEVEL__ < 9
#include __FILE__
#endif
constexpr int GH_645_CAT(after, __INCLUDE_LEVEL__) = __INCLUDE_LEVEL__;
template<class T> int GH_645_CAT(g, __INCLUDE_LEVEL__)(T t) {
  return t.other;   // Error when instantiated.
}

#if __INCLUDE_LEVEL__ == 0
static_assert(after0 == 0 && after5 == 5 && after9 == 9, "");
template int f0(int);
template int g0(int);
template int f5(int);
template int g5(int);
template int f9(int);
template int g9(int);
#endif
