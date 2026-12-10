//type:fp
//options_all:--cppcli
/// EDGcpfe/11999
using namespace System;
using System::Runtime::InteropServices::GCHandle;

class CppClass{
      public:
              GCHandle str;
              CppClass() {
                      str = GCHandle::Alloc(nullptr);
              }

              ~CppClass() {
                      str.Free();
              }
};

int main() {
      try
      {
      CppClass c;
      c.str.Target = "hello";

      Console::WriteLine( dynamic_cast<String ^>(c.str.Target) );
      return 0;
      }
      catch(...)
      {
              return 1;
      }
}
