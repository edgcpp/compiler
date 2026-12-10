/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fp
extern "C" int printf(const char *, ...);
ref class B {
public:
	static void f(int,int) {  printf("in B::f(int,int)\n"); }
};

ref class D : public B {
public:
	static void f(int%,int%){  printf("in D::f(int%%,int%%)\n"); }
};

int main()
{
	D d;
	int i = 1, j = 2;
	d.f(1, 2);
	d.f(i, j);
}
