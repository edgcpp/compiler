//remark:C++/CLI 
//options:--cppcli -tused;fp
//eccp_command:eccp_cp_gen_be

extern "C" int printf(const char *, ...);

ref class A {
public:
       virtual void f(int){printf("in A::f(int) ");}
};
ref class B : A {};
ref class C : B {};
ref class D : C {};
ref class E : D {};
ref class F : E {};
ref class G : F {};

ref class X : G {
public:
       virtual void f(int) override {printf("in X::f(int) ");}
       virtual void f(char){printf("in X::f(char) ");}
};

int main() {
       void (*f)(int);
       X x;
       G^ g = %x;
       g->f(1);
       x.f(1);
}
