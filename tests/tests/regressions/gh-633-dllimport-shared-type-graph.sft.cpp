//type:fp
//options:--microsoft --ms_c++17:--c++17 --g++ --ms_extensions
//remark: imported vtable search visits each shared reference type once

// Each level has two reference fields of the preceding type.  The graph has
// only 36 types, but following every reference path would examine L0 more
// than 2^35 times while checking the ordinary static object at the last level.
// None of the types has an imported vtable.

// Enable the search so this test exercises the visited set.
struct __declspec(dllimport) Imported {
  virtual void f();
};

struct L0 {
  int value;
};

L0 object0{};

#define DEFINE_LEVEL(N, P) \
  struct L##N { \
    const L##P& left = object##P; \
    const L##P& right = object##P; \
  }; \
  L##N object##N{};

DEFINE_LEVEL(1, 0)
DEFINE_LEVEL(2, 1)
DEFINE_LEVEL(3, 2)
DEFINE_LEVEL(4, 3)
DEFINE_LEVEL(5, 4)
DEFINE_LEVEL(6, 5)
DEFINE_LEVEL(7, 6)
DEFINE_LEVEL(8, 7)
DEFINE_LEVEL(9, 8)
DEFINE_LEVEL(10, 9)
DEFINE_LEVEL(11, 10)
DEFINE_LEVEL(12, 11)
DEFINE_LEVEL(13, 12)
DEFINE_LEVEL(14, 13)
DEFINE_LEVEL(15, 14)
DEFINE_LEVEL(16, 15)
DEFINE_LEVEL(17, 16)
DEFINE_LEVEL(18, 17)
DEFINE_LEVEL(19, 18)
DEFINE_LEVEL(20, 19)
DEFINE_LEVEL(21, 20)
DEFINE_LEVEL(22, 21)
DEFINE_LEVEL(23, 22)
DEFINE_LEVEL(24, 23)
DEFINE_LEVEL(25, 24)
DEFINE_LEVEL(26, 25)
DEFINE_LEVEL(27, 26)
DEFINE_LEVEL(28, 27)
DEFINE_LEVEL(29, 28)
DEFINE_LEVEL(30, 29)
DEFINE_LEVEL(31, 30)
DEFINE_LEVEL(32, 31)
DEFINE_LEVEL(33, 32)
DEFINE_LEVEL(34, 33)
DEFINE_LEVEL(35, 34)

#undef DEFINE_LEVEL
