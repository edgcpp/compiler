//type:fp
//options:--gnu_version=130000 --c++17
//remark:A GNU line marker naming "" with flag 2 returns to the includer

# 20 "outer.h" 1
struct A {};
# 30 "inner.h" 1
struct B {};
#warning this should be reported at line 31 of inner.h
# 22 "" 2
static_assert(__LINE__ == 22);
#warning this should be reported at line 23 of outer.h
# 15 "" 2
static_assert(__LINE__ == 15);
#warning this should be reported at line 16 of the main file

// As in GCC's modules tests, enter a file with the same name as the main
// file: returning to "" must still leave it.
# 40 __FILE__ 1
struct C {};
# 30 "" 2
static_assert(__LINE__ == 30);
#warning this should be reported at line 31 of the main file
A a;
B b;
C c;
