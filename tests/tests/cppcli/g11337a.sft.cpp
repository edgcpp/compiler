//remark:C++/CLI: no hide-instead-of-override warnings
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

extern "C" int printf(const char *, ...);
interface class A {void f(int*);};
interface class B {void f(int*);};
interface class C : A {};
interface class D : B {void f(char); /*void f(int);*/};
interface class E: C, D {};

ref class X : E {
public:
        virtual void f(int*){printf("in X::f(int*)\n");}
        virtual void f(char){printf("in X::f(char)\n");}
};

int main() {
        X x;
        E^ e = %x;
        e->f(1);
        e->f('c');
}
