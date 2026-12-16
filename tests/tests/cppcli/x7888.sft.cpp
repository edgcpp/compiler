//type:fp
//options_all:--cppcli
// EDGcpfe/12575
using namespace System;
int main() {
(void)*(String^)"abc";
((void)*(String^)"abc");
((void)*(String^)"abc", 1);
}
