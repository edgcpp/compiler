// The PCH directory is read-only, so the precompiled header file cannot be
// created. The file was explicitly requested with --create_pch, so this is a
// catastrophic error.

//type:fc
//script:./compile_pch
#include "header.h"

int main() {
  return 0;
}
