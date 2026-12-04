// Included recursively from test.mft.cpp, 10 levels deep (more than the
// default MAX_INCLUDE_FILES_OPEN_AT_ONCE).  Each level defines function
// templates before and after the nested #include, whose errors are diagnosed
// when they are instantiated at the end of the primary file, with source
// lines reread from this file.
template<class T> int CAT(f, __INCLUDE_LEVEL__)(T t) {
  return t.member;  // Error when instantiated.
}
#if __INCLUDE_LEVEL__ < 10
#include "chain.h"
#endif
constexpr int CAT(after, __INCLUDE_LEVEL__) = __LINE__;
#if __INCLUDE_LEVEL__ == 4
#line 500 "renamed.h"
#endif
template<class T> int CAT(g, __INCLUDE_LEVEL__)(T t) {
  return t.other;   // Error when instantiated.
}
constexpr int CAT(end, __INCLUDE_LEVEL__) = __LINE__;
