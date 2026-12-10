//type:fp
//options_all:--cppcli
// Deduction on param array
using namespace System;
generic <class T> void f(array<T> ^p) {}
int main() {
 array<int> ^a = { 1, 2};
 f(a);
}
