/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:fp
int i = 0;
ref class B {
public:
	static void f(int,double) { i++;}
};

ref class D : public B {
public:
	static void f(int,int){ i += 10; }
};

int main()
{
	D d;
	d.f(1, 2);
	d.f(1, 1.0);
	return i;
}
