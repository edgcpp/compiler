//type:fp
//options_all:--cppcli -Xxxxx
// EDGcpfe/12339
interface class I { };
 
ref struct RR : public I { };
 
generic <typename T>
where T : I
void f(T t) { }
