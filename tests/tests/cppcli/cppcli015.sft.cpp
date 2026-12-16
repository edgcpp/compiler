/* Created on 04/25/11. */
/* GNATS entry EDGcpfe/11657. */
//options_all:--cppcli
//type:fp
template <class dummy> struct X {
  class c_i;
  class Y {
    template <class D> friend class X<D>::c_i;
  };
};
