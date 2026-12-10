//remark:C++/CLI handle variables not explicitly initialized
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

template <class T> void f(T) {}
ref class X { private: X(){} };
generic <typename T> where T : X void g(T) {
      T t;
      struct X {
              void h() {
                      T t;
#ifdef NEG
                      f(t);
#endif
              }
      };
      X x;
      x.h();
}

