/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fp
extern "C" int printf(const char *, ...);
ref class E {void f(int){printf("in E::f(int)\n");} };
ref class F : E { void f(char){printf("in F::f(char)\n");} };
ref class G: F {};

ref class X : G {
public:
	virtual void f(int){printf("in X::f(int)\n");}
	virtual void f(char){printf("in X::f(char)\n");}
};

int main() {
	X x;
	x.f(1);
	x.f('c');
}
