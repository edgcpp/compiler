//remark:C++/CLI multiple data member declarators with in-class initializers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

ref class Bug{
public:
        static int a = 4, b = 8;        //Compiler complains on this
};

int main(){
        static int a = 4, b = 6;        //This works
        Console::WriteLine(L"this test should compile fine");
        return Bug::a + Bug::b - 12;

}

