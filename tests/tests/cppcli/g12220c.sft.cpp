//remark:C++/CLI named overriding displaces implicit overriding
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
using namespace System::Collections::Generic;

generic<typename T>
public interface class J
{
};

generic<typename T>
public interface struct I : ICollection<T>, J<T>
{
};

generic<class U>
public ref class Test : I<int>, I<Boolean>, J<int>
{
public:
// Inherited virtual methods' implementation
  // From ICollection<int>:
  virtual void CopyTo(array<int> ^arr, Int32 arrayIndex){}
  virtual void Add(int i) = ICollection<int>::Add {}
  virtual void Clear() = ICollection<int>::Clear {return;}
  virtual bool Contains(int i) = ICollection<int>::Contains {return true;}
  virtual bool Remove(int i) = ICollection<int>::Remove {return true;}
  virtual IEnumerator<int> ^GetEnumerator(){return nullptr;}
  virtual bool GetIsReadOnly() = ICollection<int>::IsReadOnly::get {return true;}
  virtual int GetCount() = ICollection<int>::Count::get {return 1;}

  // From ICollection<Boolean>:
  virtual void CopyTo(array<Boolean> ^arr, Int32 arrayIndex){}
  virtual void Add2(bool b) = ICollection<Boolean>::Add{}
  virtual void Clear2() = ICollection<Boolean>::Clear{return;}
  virtual bool Contains2(bool b) = ICollection<Boolean>::Contains{return false;}  virtual bool Remove2(bool b) = ICollection<Boolean>::Remove{return false;}
  virtual IEnumerator<Boolean> ^GetEnumerator2() new sealed = Collections::Generic::IEnumerable<Boolean>::GetEnumerator {return nullptr;}
  virtual bool GetIsReadOnly2() = ICollection<Boolean>::IsReadOnly::get {return
false;}
  virtual int GetCount2() = ICollection<Boolean>::Count::get {return 0;}

  virtual Collections::IEnumerator ^GetEnumerator3() new sealed = Collections::IEnumerable::GetEnumerator{ return nullptr; }
};
