//remark:C++/CLI overriding with multiple properties in a derived class
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

//type:fp
//options_all:--cppcli 
using namespace System;

generic <class T>
public value class V
{
public:

       static const int mv = 100;
};

generic <class T>
public  interface class IPro
{
       property V<T>^ p7;
       property V<T>^ p8[ V<T> ]
       {
               V<T>^ get( V<T> index );
               void set( V<T> index, V<T>^ value );
       }
};

public ref class A : public IPro<int>
{
public:
       virtual property V<int>^ p7;

       property V<int>^ p8[ V<int> ]
       {
               virtual V<int>^ get( V<int> index )
               {
                       return V<int>();
               }
               virtual void set( V<int> index, V<int>^ value )
               {
               }
       }
};

int main()
{
       int retval = 0;
       A^ a = gcnew A;
       V<int> v;
       retval += a->p8[v]->mv - 100;

       Console::WriteLine("Return Code: {0}", retval );
       return retval;
}

