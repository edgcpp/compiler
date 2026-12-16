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
};

int main()
{
        D d;
        d.f(1);
        return !pass;
}
