//type:fp
//options_all:--cppcli
// for-each has special case for CLI arrays
// EDGcpfe/12134
using namespace System;
class N {};
void f(...array<N*> ^arr) {
for each (N* n in arr);
}
