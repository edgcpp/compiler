/* Created on 02/22/12. */
/* GNATS entry EDGcpfe/12292. */
//options_all:--cppcli
//type:fp
public interface struct I {
  interface struct IN {
      void f();
  };
};

ref struct R: I::IN {
  virtual void g() = IN::f;
};
