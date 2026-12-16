//remark:C++/CLI overriding properties with named overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
using namespace System::Collections::Generic;
generic<class T> public ref struct list : IEnumerable<T> {
  list();
  virtual IEnumerator<T>^ GetEnumerator();
  virtual Collections::IEnumerator^ boo1() = Collections::IEnumerable::GetEnumerator  {return GetEnumerator();}
  ref struct enumerator : IEnumerator<T>
  {
    enumerator(list<T>^);
    ~enumerator();
    property T Current {
      virtual T get();
    }
    virtual Object^ boo() = System::Collections::IEnumerator::Current::get;
    virtual bool MoveNext();
    virtual void Reset(void) {};
  };
};

