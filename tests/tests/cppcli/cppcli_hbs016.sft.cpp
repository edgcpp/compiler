/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fn
extern "C" int printf(const char *, ...);
interface class A {static void f(int);};
interface class B {};
interface class D {};
interface class E {};
interface class C : A, B { };
interface class F : D, E { static void f(char); };
interface class G: C, F {};

ref class X : G {
public:
	virtual void f(int){printf("in X::f(int)\n");}
	virtual void f(char){printf("in X::f(char)\n");}
};

int main() {
	void (*f)(int);
	X x;
	G^ g = %x;
	g->f(1);
//	f = &G::f;
}
