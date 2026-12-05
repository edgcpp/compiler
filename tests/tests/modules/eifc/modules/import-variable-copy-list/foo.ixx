module;
#include "conv.h"

export module foo;

export constexpr C conv{};

/* Copy-list-initialization of a scalar from a single element is
   copy-initialization, which does not consider the explicit conversion
   function.  Direct-list-initialization is direct-initialization, which
   does. */
export constexpr int x_copylist = {conv};
export constexpr int x_directlist{conv};
