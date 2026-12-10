/* Created on 05/16/11. */
/* GNATS entry EDGcpfe/11709. */
//options_all:--cppcli --set_flag=generic_arity_overload_allowed
//type:fn
generic <typename T> ref class A {};
generic <typename T, typename T2> ref class A {};
generic <typename T, typename T2> ref class A {};
