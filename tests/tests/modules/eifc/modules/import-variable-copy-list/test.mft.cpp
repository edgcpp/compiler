//type:rp
//module_files:foo.ixx
//options_all:--module_import_diagnostics -d-module_report --c++20 --modules

/* The class is defined in a header included by both translation units, so
   the importing translation unit has the conversion functions it needs to
   evaluate the initializers. */
#include "conv.h"

import foo;

static_assert(x_copylist == 2, "copy-list-initialization uses operator short");
static_assert(x_directlist == 7,
              "direct-list-initialization uses the explicit operator int");

int main() { return 0; }
