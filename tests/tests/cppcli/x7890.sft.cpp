//type:fn
//options_all:--cppcli
// EDGcpfe/12575
using namespace System;
int main() {
  *(String^)"abc";
  (*(String^)"abc", 1);
  (void)*(String^)"abc";
}
