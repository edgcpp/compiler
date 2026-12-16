/* Created on 09/20/11. */
/* GNATS entry EDGcpfe/12171. */
//options_all:--cppcli
//type:fp
typedef System::String String;

ref struct B {
 virtual property String ^p {
   String ^get();
 }
};
interface struct I {
 virtual property String ^p {
   String ^get();
 }
};

ref struct D: B, I {
};

void g(D ^h) {
 String ^s = h->p;
}

