//type:fp
//options_all:--cppcli
// EDGcpfe/12230
// From Microsoft meopts_newsyntax_unary_op_MemberSelect_007_001.C:

/*
        Here I have a class D which has a  property which returns R^. Class R has an operator -> and returns B%. C++ rules say that 
        operator -> must return a handle or the class which it returns must have an overloaded operator ->. 

        Here that is not the case and class B does not have an operator -> but it does have access to foo as it derives from B.
        So, this should work. In beta2, we were asserting on this code.

        VSW:532311
*/

using namespace System;

ref struct B
{
        int foo()
        {
                Console::WriteLine(__FUNCSIG__);
                return 0;
        }
};
ref struct R : B
{
        B% operator ->()
        {
                Console::WriteLine(__FUNCSIG__);
                return *(gcnew B);
        }
};

ref struct  D
{
        R^ myobj;

        property R^ prop
        {
                R^ get()
                {
                        return myobj;
                }

                void set(R^ value)
                {
                        myobj = value;
                }
        }
};

int main()
{
        D^ inst = gcnew D;
        int nret = inst->prop->foo();
        Console::WriteLine("Return value is {0}",nret);
        return nret;
}
