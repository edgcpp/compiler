//type:fp
//options_all:--cppcli
// EDGcpfe/12367
using namespace System;
using namespace System::Runtime::CompilerServices;
[AttributeUsage(AttributeTargets::All)]
public ref struct MyAttribute : Attribute
{
  MyAttribute() {}
};
public delegate void MyEventHandler(Object^ sender);
public interface class MyInterface
{
  event MyEventHandler^ Event;
};
public ref class MyClass3 : MyInterface
{
public:
  [method: MyAttribute]
  virtual event MyEventHandler^ Event;
};
int main() { gcnew MyClass3(); return 0; }
