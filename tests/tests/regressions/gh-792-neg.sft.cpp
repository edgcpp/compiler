//type:fn
//options:--c++20 --g++ --gnu_version=150000:--ms_c++20 --microsoft_version 1950:--c++17 --clang --clang_version=210100:--c++17 --g++ --gnu_version=70500
// Designators that name several members of an anonymous struct initialize
// that one member, but these remain errors.  In Clang mode, the first is a
// warning and the second is accepted.  GNU and Microsoft C++20 modes reject
// the last three for mixing designated and positional initializers.  GNU
// modes before g++ 8.1 reject all designators of members of an anonymous
// struct without braces.  (g++ accepts e and d, applying .y to the nested
// anonymous struct; clang++ and earlier EDG versions reject them.)

struct S { int k; struct { int x, y; }; };
struct A { int k; union { int a; float b; }; };
struct B { union { struct { int x; }; }; int z; };
struct C { struct { union { struct { int x; }; }; }; int w; };

S s = {.y = 2, .x = 1};          // Error: out of order.
A a = {.a = 1, .b = 2.0f};       // Error: two members of an anonymous union.
B b = {{{.z = 7}}};              // Error: z is not in the anonymous struct.
C c = {{{{.w = 1}}}};            // Error: w is not in the anonymous struct.
struct E { struct { int x, y; }; };
E e[2] = {1, .y = 2};            // Error: .y applies to the array.
struct D : S { int v; };
D d = {1, .y = 2};               // Error: .y applies to D, not to its base.
S t = {0, 1, .y = 2};            // Error only before g++ 8.1.
