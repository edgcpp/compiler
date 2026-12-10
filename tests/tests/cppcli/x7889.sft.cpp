//type:cn
//options_all:--cppcli
// EDGcpfe/12575
using namespace System;
int main() {
*(String^)"abc";
(*(String^)"abc");
(*(String^)"abc", 1);
}
