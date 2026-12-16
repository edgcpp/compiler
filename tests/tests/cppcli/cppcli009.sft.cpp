/* Created on 04/12/11. */
/* GNATS entry EDGcpfe/11623. */
//options_all:--cppcli
//type:cn
#line 1 "test.c"
#using<mscorlib.dll>


private ref struct S1  {
static property int p1 {
int p1::get();
void p1::set(int); }

};

int __cdecl main() {
S1 ^h = (nullptr);
(h->p1::p1::set(1));
int i = (h->p1::p1::get());
((*h).p1::p1::set(1));
i = ((*h).p1::p1::get());
S1::p1 = 1;
i = S1::p1; return 0;
}
