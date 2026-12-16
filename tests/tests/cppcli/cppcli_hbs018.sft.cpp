/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fp
extern "C" int printf(const char *, ...);
interface struct A {public: void f(int);};
interface struct B {};
interface struct D {};
interface struct E {};
interface struct C : A, B { };
interface struct F : D, E { };
interface struct G: C, F {};

ref struct X : G {
public:
	virtual void f(int){printf("in X::f(int)\n");}
	virtual void f(char){printf("in X::f(char)\n");}
};

int main() {
	X x;
	G^ g = %x;
	g->f(1);
	g->f('c');
}
