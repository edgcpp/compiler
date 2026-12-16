//remark:C++/CLI generated ctors for value classes
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
 
public value class Foo : IComparable<Foo>
{
  public:
  Foo(int)
  { }
 
  virtual int CompareTo(Foo)
  {
    return 0;
  }
};
 
Foo^ func(Foo f)
{
  Foo ^ retval;
  retval = gcnew Foo(); 
  retval = gcnew Foo(f);
  return retval;
}
