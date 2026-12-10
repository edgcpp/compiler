/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fp
ref class C {};
generic <typename T, typename T2> where T : C where T2: C  ref class A {};
