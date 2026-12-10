/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fp
extern "C" int printf(const char *, ...);
ref struct A {virtual void f(int);};
ref struct B : A {};
ref struct C : B {};
ref struct D : C {};
ref struct E : D {};

ref struct X : E {
public:
	virtual void f(int) override {printf("in X::f(int)\n");}
	virtual void f(char){printf("in X::f(char)\n");}
};

int main() {
	X x;
	E^ e = %x;
	e->f(1);
	e->f('c');
}
