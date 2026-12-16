/* Created on 07/22/11. */
/* GNATS entry EDGcpfe/11894. */
//options_all:--cppcli
//type:fn
interface struct I {
  property int p {
    int get();
  }
};

value class V: I {
};
