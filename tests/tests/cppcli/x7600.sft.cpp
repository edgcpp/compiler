//type:cn
//options_all:--cppcli
// Operator synthesis
// EDGcpfe/11973
using namespace System;

static int nRet = 0;

delegate void MyDelegate(int);
ref class X
{
public: 
        void Func(int i)
        {
                nRet += i;
        };
};

ref class X1
{
public: 
        void Func2(int i)
        {
                nRet *= i;
        };
};

int main()
{
        {       X ^pX1 = gcnew X(); // Declare instances to which we~Rll delegate                
		X1 ^pX2 = gcnew X1(); // Declare instances to which we~Rll delegate
                // Declare and initialize the delegate
                MyDelegate^ Deleg1 = gcnew MyDelegate(pX1, &X::Func);
                MyDelegate^ Deleg2 = gcnew MyDelegate(pX2, &X1::Func2);
                MyDelegate^ const compos = Deleg1 + Deleg2;

                compos += Deleg1; // should err
                compos -= Deleg1; // should err
                compos = compos + Deleg2; // should err
                compos = compos - Deleg2; // should err

                compos(3);
        }
        return 1;
};
