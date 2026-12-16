/* Created on 04/11/11. */
/* GNATS entry EDGcpfe/11358. */
//options_all:--cppcli --parse_templates
//type:fp
template <class T> void f(T p) {
 T::typeid;
};
int main() {                       
 f(1);
}      
