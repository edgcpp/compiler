//type:fp
//options_all:--cppcli
// EDGcpfe/12194
/*
        For an expression such as expr->R::F, if R is a hidebysig class, lookup begins in R. 
        Normal hidebysig rules apply, and thus a name set including names found in base classes of R is possible.

        It also tests the following rule:

        Thus, when a base class, B, of R, is a hidebyname class, if the name is not found in that class, 
        lookup continues in the base classes of B. If the name is found in B, the names from B are 
        included in the overload set, and lookup does not continue in the base classes of B.
*/

using namespace System;

ref class Base
{
        public:
                int foo()
                {
                        Console::WriteLine("Base");
                        return 0;
                }
};

ref class Derived : Base
{
        protected:
                int foo()
                {
                        Console::WriteLine("Base");
                        return 0;
                }
};
ref class A : Derived
{
        public:
                int foo(int val)
                {
                        Console::WriteLine("A");
                        return 1;
                }
};

ref class B : A
{
        public:
        int foo()
                {
                        Console::WriteLine("B");
                        return 2;
                }
};

ref class C : B
{
        public:
        int foo(int val)
                {
                        Console::WriteLine("C");
                        return 3;
                }

};

int main()
{
        int nret = 0;
        C ^obj = gcnew C;
        nret += obj->A::foo();
        Console::WriteLine("Return value {0}",nret);
        return nret;

}
