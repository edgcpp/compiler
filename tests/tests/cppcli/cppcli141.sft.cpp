/* Created on 10/14/11. */
/* GNATS entry EDGcpfe/12340. */
//options_all:--cppcli --xref=x.out
//type:fp
interface class I { };

ref struct RR : public I { };

generic <typename T>
where T : I
void f(T t) { }
