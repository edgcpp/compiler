//type:fn
//options:--c23 --gnu_version=150000:--c23 --clang --clang_version=210000
//remark:[GH #761] Bit-field wider than its _BitInt type
// The width of a bit-field of type _BitInt(N) cannot exceed N, even though
// the type can be larger than N bits (_BitInt(24) and _BitInt(17) take 4
// bytes on most targets).

struct S {
  _BitInt(24) a : 25;           // Error.
  unsigned _BitInt(17) b : 18;  // Error.
  _BitInt(65) c : 66;           // Error.
};
