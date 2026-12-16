//type:fn
//options_all:--cppcli
// Parameter arrays
using namespace System;
template <class T>
void Foo(...T z)
{
}
int main() { 
  Foo(gcnew array<int>(4));
  Foo(gcnew array<Object^>(4), gcnew array<Object^>(4)); // Deduction failure
  Foo(4,5,6); // Deduction failure
}
