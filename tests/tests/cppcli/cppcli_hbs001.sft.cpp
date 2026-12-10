/* Created on 02/07/11. */
/* GNATS entry EDGcpfe/11309. */
//options_all:--cppcli
//type:cn

bool pass = false;
ref class B {
public:
	static void f(int) { pass = true;}
};

private ref class D : public B {
	static void f(int,int){}
};

int main()
{
	D d;
	d.f(1,1);
	return !pass;
}
