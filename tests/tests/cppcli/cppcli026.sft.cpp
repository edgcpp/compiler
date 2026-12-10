/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli
//type:fn
ref class C {};
generic <typename T> where T: C,C ref class A {};
