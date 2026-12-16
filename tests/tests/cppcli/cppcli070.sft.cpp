/* Created on 06/20/11. */
/* GNATS entry EDGcpfe/11736. */
//options_all:--cppcli
//type:fn
interface class IMethod {
  void F();
};
interface class JMethod {
  void F();
};
ref struct C: JMethod {
  virtual void G() = JMethod::F {}
};

generic<typename X> where X : IMethod, C
  void G1(X x) {
  x->F();
}

