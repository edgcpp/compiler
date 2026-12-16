//type:fp
//options_all:--cppcli
// Enum can be boxed so a memember function can be called.
using namespace System;
public enum class E { x };
void f() {
E e = E::x;
e.ToString();
}
