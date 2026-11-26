//type:fp
//options:--c++11 --gnu_version 150300:--c++11 --clang_version 190100

static_assert(
  __is_same(decltype(__atomic_always_lock_free(sizeof(char), 0)), bool),
  "");
static_assert(
  __is_same(decltype(__atomic_always_lock_free(sizeof(char[3]), 0)), bool),
  "");
static_assert(
  __is_same(decltype(__atomic_is_lock_free(sizeof(char), 0)), bool),
  "");
#ifdef __clang__
static_assert(
  __is_same(decltype(__c11_atomic_is_lock_free(sizeof(char))), bool),
  "");
#endif
