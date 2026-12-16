/* Created on 07/15/11. */
/* GNATS entry EDGcpfe/11845. */
//type:fn
//options_all:--cppcli

generic <class T, class U, class V>
where T : U
where U : T, V
public ref class GR {
};

