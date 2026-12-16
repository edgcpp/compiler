//type:fp
//options_all:--cppcli
// EDGcpfe/12017
// Type in functional-notation cast is mapped to fundamental type.
#using<mscorlib.dll>
using namespace System;

int main() {

        int i = 30;
        Int32 val1 = Int32(10);
        Int32 val2 = Int32(i+2);

        if(!(val1.ToString()->Equals("10") ) )
                return 1;

        if(!(val2.ToString()->Equals("32") ) )
                return 2;

        return(0);

}
