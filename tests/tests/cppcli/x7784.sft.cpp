//type:fp
//options_all:--cppcli
// EDGcpfe/12179
// Use of property get access that returns handle to CLI array to get
// something subscriptable
using namespace System;
void f() {
  System::Reflection::ReflectionTypeLoadException^ e;
  Console::WriteLine(e->LoaderExceptions[0]);
}
