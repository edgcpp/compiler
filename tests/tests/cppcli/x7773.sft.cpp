//type:fn
//options_all:--cppcli
//options::-DPRIVATE;fp
// Non-function members can hide functions in hide-by-sig lookup,
// but only if the non-function member is accessible.
// EDGcpfe/12194
ref class A {
public:
        void f(int){}
};

ref class B : public A {
#ifdef PRIVATE
private:
#else
public:
#endif
        int f;
};

ref class C : public B {
public:
        void f(int,int){}
};

int main()
{
        C^ c = gcnew C();
        c->f(1);
        c->f(1,2);
}
