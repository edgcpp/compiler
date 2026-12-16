//type:fp
//options_all:--cppcli
// EDGcpfe/11980
// String literals
using namespace System;

int main(){
        int result = 0;
        String^ s = (result ? L"Failed" : L"Passed");

        if(s->Equals(L"Passed"))                return 0;
        return 1;
}
