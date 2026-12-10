//remark:C++/CLI generated ctors for value classes
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

using namespace System;
 
public value class Foo : IComparable<Foo>
{
  public:
  Foo()
  { }
 
  virtual int CompareTo(Foo)
  {
    return 0;
  }
};
 
Foo^ func(Foo f)
{
  Foo ^ retval;
  retval = gcnew Foo();  // OK
  retval = gcnew Foo(f); // Crashes
  retval = gcnew Foo(      // Crashes
  return retval;
}
