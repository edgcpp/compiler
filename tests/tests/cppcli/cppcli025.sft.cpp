/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
interface class I {};
generic <typename T> where T: I,I ref class A {};
