/* Created on 04/11/11. */
/* GNATS entry EDGcpfe/11358. */
//options_all:--cppcli
// T::typeid
//type:fp
value struct A {
	value class B {};
};
typedef A ^T;
int main() {                       
 A::B::typeid;
}           

