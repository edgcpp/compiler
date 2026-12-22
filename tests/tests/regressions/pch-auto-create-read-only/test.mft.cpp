// The PCH directory is read-only, so the precompiled header file cannot be
// created. The compilation should continue without it.

//type:fp
//script:./compile_pch
#include "header.h"

int main() {
  return 0;
}
