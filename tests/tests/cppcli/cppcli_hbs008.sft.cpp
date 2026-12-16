/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fp
extern "C" int printf(const char *, ...);

ref class A {
public:
	virtual void f(int){printf("in A::f(int)\n");}
};
ref class B : A {};
ref class C : B {};
ref class D : C {};
ref class E : D {};
ref class F : E {};
ref class G : F {};

ref class X : G {
public:
	virtual void f(int) override {printf("in X::f(int)\n");}
	virtual void f(char){printf("in X::f(char)\n");}
};

int main() {
	void (*f)(int);
	X x;
	G^ g = %x;
	g->f(1);
	x.f(1);
}
