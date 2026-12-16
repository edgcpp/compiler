//type:fp
//options_all:--cppcli
// EDGcpfe/12255
// Reduced from Microsoft nullptr_functions_overloading_overloading002_001.C
using namespace System;

int function(Object ^ pO)
{
        Console::WriteLine("funtion(Object ^)");
        return 1;
}
int function(interior_ptr<Object ^> pO)
{
        Console::WriteLine("funtion(Object ^ *gc)");
        return 1;
}
int function(Int32 ^ pI)
{
        Console::WriteLine("funtion(Int32 ^)");
        return 1;
}
int function(interior_ptr<Int32> pI)
{
        Console::WriteLine("funtion(Int32 *gc)");
        return 1;
}
int function(Int32 * pI)
{
        Console::WriteLine("funtion(Int32 *)");
        return 0;
}

int main()
{
        int nret = 0;
        nret += function(0);
        Console::WriteLine("Return Value:{0}", nret);
        return nret;
}
