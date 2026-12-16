//type:fp
//options_all:--cppcli
// hide-by-sig lookup
bool pass = false;
ref class B {
public:
        static void f(int) { pass = true;}
};

ref class D : public B {
public:
        static void f(int,int){}
	void g() { f(1); }
};

int main()
{
        D d;
        d.g();
        return !pass;
}
