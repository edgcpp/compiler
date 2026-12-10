//type:fp
//options:--c++17
//require:CREATE_LEXICAL_TYPEREFS 1
//remark:Avoid repeated traversal of collapsed reference aliases

// The result and written operand of each collapse are the same alias.
// Checking the default argument must follow that edge only once per level.
#define COLLAPSE(N, PREV) using R##N = R##PREV&&;
using R0 = int&;
COLLAPSE(1, 0)    COLLAPSE(2, 1)    COLLAPSE(3, 2)    COLLAPSE(4, 3)
COLLAPSE(5, 4)    COLLAPSE(6, 5)    COLLAPSE(7, 6)    COLLAPSE(8, 7)
COLLAPSE(9, 8)    COLLAPSE(10, 9)   COLLAPSE(11, 10)  COLLAPSE(12, 11)
COLLAPSE(13, 12)  COLLAPSE(14, 13)  COLLAPSE(15, 14)  COLLAPSE(16, 15)
COLLAPSE(17, 16)  COLLAPSE(18, 17)  COLLAPSE(19, 18)  COLLAPSE(20, 19)
COLLAPSE(21, 20)  COLLAPSE(22, 21)  COLLAPSE(23, 22)  COLLAPSE(24, 23)
COLLAPSE(25, 24)  COLLAPSE(26, 25)  COLLAPSE(27, 26)  COLLAPSE(28, 27)
COLLAPSE(29, 28)  COLLAPSE(30, 29)  COLLAPSE(31, 30)  COLLAPSE(32, 31)
#undef COLLAPSE

template<class T = R32> struct S {};
template<class T, class U> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
static_assert(same<S<>, S<int&>>);
