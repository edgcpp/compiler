//type:fp
//options_all:--cppcli -Xxxxx
// EDGcpfe/12339
interface class I { };
 
generic <typename T> ref struct RR : public I { };
 
generic <typename T>
where T : RR<T>
void f(T t) { }
 
