/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
ref class Z {};
generic <typename T> void f(T) {}
generic <typename T> where T : Z void f(T) {}
