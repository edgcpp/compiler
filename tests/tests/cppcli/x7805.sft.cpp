//type:cn
//options_all:--cppcli
// EDGcpfe/12431
int main()
{
        int %ti1 = 8; // error
        bool %tb1 = true; // error
        char %tc1 = (char)0xFF; // error
}
