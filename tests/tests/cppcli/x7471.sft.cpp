//type:fp
//options_all:--cppcli
// Parameter arrays
using namespace System;
template <class T>
void Foo2(...array<T>^ k)
{
}
int main() { 
  Foo2(gcnew array<int>(4));  // Okay
  Foo2(gcnew array<Object^>(4), gcnew array<Object^>(4));  // Okay
  Foo2(4,5,6);  // Okay
}
