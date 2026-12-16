//type:fp
//options_all:--cppcli
// Array covariance conversion on return type of conversion function.
using namespace System;

public interface struct J { };
public interface struct I : J { };
public ref struct X : I { };
public ref struct Y : X { };


public ref struct B
{
        static operator array<I^>^(B^) { return gcnew array<I^>(1); }
        static operator array<X^>^(B^) { return gcnew array<X^>(2); }
};

int f2(System::Array^) { return 1; }

int main()
{
        B^ b = gcnew B;
        if(f2(b) == 1);
}
