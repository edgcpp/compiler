//remark:C++/CLI enumerator overflow wraparound
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

typedef Byte mytype;
public enum EType1 : mytype
{ maxi = mytype::MaxValue,
wraparound };

int main()
{
//      Console::WriteLine((int)wraparound);
//      Console::WriteLine((int)maxi);
        return (wraparound > maxi) ? 1 : 0;
}

