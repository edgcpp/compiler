//type:fp
//options_all:--cppcli -DPRIVATE
// EDGcpfe/12194
/*
* When lookup creates a set of functions for overload resolution to consider, 
* it shall only have functions that are accessible. 
*/
using namespace System;

ref class A
{
        public:
                int foo()
                {
                        Console::WriteLine("A");
                        return 0;
                }
};

ref class B : A
{
#ifdef PRIVATE 
        private:
#elif PROTECTED
        protected
#endif
        int foo()
                {
                        Console::WriteLine("B");
                        return 1;
                }
};

ref class C : B
{
        public:
        int foo(int val)
                {
                        Console::WriteLine("C");
                        return 1;
                }

};

int main()
{
        int nret = 0;
        C ^obj = gcnew C;
        nret += obj->foo();
        Console::WriteLine("Return Value {0}",nret);
        return nret;

}
