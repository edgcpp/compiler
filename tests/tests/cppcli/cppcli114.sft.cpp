/* Created on 08/20/11. */
/* GNATS entry EDGcpfe/11981. */
//options_all:--cppcli
//type:fn
using namespace System;



public  ref class A {
public:
        template<class T> property T Foo
        {
                T get();
                void set(T);
        };
        T value;
};


int main() {
        Int32 retval = 0;


        A^ a = gcnew A;
        Int32 i = 32;

        a->set_Foo<Int32>(i);
        retval += test(__LINE__, 32, a->get_Foo<Int32>());
        retval += test(__LINE__, 32, a->get_Foo<Double>());
        retval += test(__LINE__, 32, a->Foo<Single>());


        Console::WriteLine("Exit code: {0}\n", (retval));
        return retval;
}
