//type:fp
//options_all:--cppcli
// EDGcpfe/12008
// reinterpret_cast on handles
// From Microsoft test suite
using namespace System;

ref struct X
{
        int first;
        int second;
        Object ^pObj;
};

ref struct Y
{
        int first;
        int second;
};

int main()
{
        X ^x = gcnew X;
        x->first = 10;
        x->second = 20;

        //warning C4669: 'reinterpret_cast': unsafe conversion: 'X' has managed members
        Y ^y = reinterpret_cast<Y^>(x);
        Y ^y2 = reinterpret_cast<Y^>(y);

        return 0;
}
