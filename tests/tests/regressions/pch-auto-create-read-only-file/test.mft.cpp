// A read-only file with the name of the precompiled header file already exists.
// Only the file is read-only, not the PCH directory, so it can still be deleted
// and replaced, and no warning is issued.

//type:fp
//script:./compile_pch
#include "header.h"

int main() {
  return 0;
}
