#include "guides.h"

F(const char *) -> F<const char *>;

using A = decltype(S(0));
using G = decltype(F(0));
using H = decltype(F(0, 1));
using I = decltype(S("a"));
using J = decltype(F("a"));
static_assert(same<A, S<int>> && same<G, F<int>> && same<H, F<int>>, "");
static_assert(same<I, S<const char *>> && same<J, F<const char *>>, "");

#if __cplusplus > 201703L
using D = decltype(N::C(0L));
#endif
