//type:fn
//options_all:--c++20
//options:--clang --clang_version=140000:--g++ --gnu_version=130300
//remark:A zero bound is not an omitted bound in a qualification conversion

bool f(int *const (*p)[3]) {
  const int *const (*same)[3] = p;
  const int *const (*unknown)[] = p;
  const int *const (*zero)[0] = p;  // Error: the bounds differ.
  return same && unknown && zero;
}
