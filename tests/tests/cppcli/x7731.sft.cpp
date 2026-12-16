//type:fp
//options_all:--cppcli
// Investigate for-each search for IEnumerable base class
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
#include <stdio.h>

ref struct Ones: Collections::IEnumerable,
                 Collections::Generic::IEnumerable<int> {

  ref struct OneEnumerator: Collections::IEnumerator {
    int n;
    OneEnumerator(): n(0) {}
    virtual bool MoveNext() {
      printf("%s\n", "OneEnumerator::MoveNext");
      if (n < 4) {
        ++n;
        return true;
      } else {
        return false;
      }
    }
    virtual void Reset() { n = 0; }
    virtual property Object^ Current {
      Object^ get() { return gcnew int(1); }
    }
  };
  virtual Collections::IEnumerator^ ImplGetEnumerator()
     = Collections::IEnumerable::GetEnumerator {
    return gcnew OneEnumerator;
  }
  ref struct GenEnumerator: Collections::Generic::IEnumerator<int> {
    int n;
    GenEnumerator(): n(0) {}
    ~GenEnumerator() {}
    virtual bool MoveNext() {
      printf("%s\n", "GenEnumerator::MoveNext");
      if (n < 3) {
        ++n;
        return true;
      } else {
        return false;
      }
    }
    virtual void Reset() { n = 0; }
    virtual property int CurrentInt {
      int get()
         = Collections::Generic::IEnumerator<int>::Current::get {
        printf("%s\n", "(strong get)\n");
        return 1;
      }
    }
    virtual property Object^ Current {
      Object^ get() {
        printf("%s\n", "(weak get)\n");
        return gcnew int(1);
      }
    }
  };
  virtual Collections::Generic::IEnumerator<int>^ ImplGenGetEnumerator()
     = Collections::Generic::IEnumerable<int>::GetEnumerator {
    return gcnew GenEnumerator;
  }
};

int main() {
  Ones ones;
  int k = 0;
  for each(int ^hi in ones) {
    printf("Iteration %d: \n", ++k);
  }
}

