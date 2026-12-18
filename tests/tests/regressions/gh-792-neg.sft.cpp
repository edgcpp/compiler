//type:fn
//options:--c++20 --g++ --gnu_version=150000:--ms_c++20 --microsoft_version 1950:--c++17 --clang --clang_version=210100
// Designators that name several members of an anonymous struct initialize
// that one member, but these remain errors.  In Clang mode, only the last one
// is an error (the first is a warning).

struct S { int k; struct { int x, y; }; };
struct A { int k; union { int a; float b; }; };
struct B { union { struct { int x; }; }; int z; };

S s = {.y = 2, .x = 1};          // Error: out of order.
A a = {.a = 1, .b = 2.0f};       // Error: two members of an anonymous union.
B b = {{{.z = 7}}};              // Error: z is not in the anonymous struct.
