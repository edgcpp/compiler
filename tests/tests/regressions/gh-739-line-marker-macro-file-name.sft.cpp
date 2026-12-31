//type:fp
//options:--gnu_version=130000 --c++17:--gnu_version=130000 --c++17 -DFLAG;fn
//remark:A GNU line marker's file name operand is macro-expanded

// As in GCC, the file name operand of a line marker is macro-expanded, but
// the flags that follow it are not (a macro there is an error).

#define FILE_NAME "renamed.h"
#define ENTER_FLAG 1

# 11 __FILE__ 1
struct A {};
# 20 FILE_NAME 1
struct B {};
#warning this should be reported at line 21 of renamed.h
# 30 "main.cpp"
static_assert(__LINE__ == 30);
#ifdef FLAG
# 40 "other.h" ENTER_FLAG
#endif /* FLAG */
A a;
B b;
