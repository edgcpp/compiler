//type:fp
//options_all:--cppcli
// EDGcpfe/12005
// Test from Microsoft suite
#using <mscorlib.dll>
using namespace System;

value struct V { int i; };

int main()
{
        int nRet = 0;

         Int32 ^ pbi = 5;

        if( pbi == 0 )
        {
                Console::WriteLine("Failed");
                nRet++;
        }
        else
                Console::WriteLine("Success");

        if( *pbi != 5 ) nRet++;

        V v = {99};
         V ^ pbv = v;

        if( pbv == nullptr )
        {
                Console::WriteLine("Failed");
                nRet++;
        }
        else
        {
                Console::WriteLine("Success");
        }

        if( pbv->i != 99 ) nRet++;

        return nRet;
}
