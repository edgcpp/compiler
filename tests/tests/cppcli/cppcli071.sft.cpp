/* Created on 06/20/11. */
/* GNATS entry EDGcpfe/11736. */
//options_all:--cppcli
//type:fp
interface struct I {
void f();
};
generic<typename T> where T: I
void g(T t) {
t->f();
}
