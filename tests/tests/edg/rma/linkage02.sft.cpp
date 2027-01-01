//options_all:-r -x -tused --disable-expensive-check=checking_pragmas
//options: --strict;cn:;ln

extern "C" {
  struct S {
    int a,b,c;
    friend void h();
    friend void f() { extern void g(); g(); h(); };
  };
}
main() { f(); }

