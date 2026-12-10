//type:fp
//options_all:--cppcli
// for-each with multi-dimensional array
extern "C" int printf(const char *,...);
struct A {
  int m;
  A(int i) : m(i)     { printf("A(%d)\n", m); }
  operator int()      { return m; }
};
int main() { 
  A a2[2][2] = { { 10, 20 }, { 30, 40 } };
  for each (A a in a2) printf("%d\n", (int)a);
} 
