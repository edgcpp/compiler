//type:fp
//options_all:--c++20
// Exporting a static_assert-declaration is valid since P2615R1.

export module MOD;

export {
  struct S {
    void mem_func();
    int mem_var;
    template<typename T> T templ_func(T x);
  };

  static_assert(sizeof(S) == sizeof(int));
}
