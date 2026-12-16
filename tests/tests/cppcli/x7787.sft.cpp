//type:fp
//options_all:--cppcli
// Conversion from CLI array to IEnumerable<T>, generic cases
using namespace System::Collections::Generic;
ref class A {};
generic <class T>
where T : A
void f(array<T> ^p) {
  IEnumerable<T> ^h = p;
  IEnumerable<A^> ^h2 = p;
}
