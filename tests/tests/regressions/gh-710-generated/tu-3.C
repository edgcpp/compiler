#include "common.h"

long l;
static_assert(same<decltype(B(&l)), B<long>>);
static_assert(same<decltype(A(&l)), C<long>>);
