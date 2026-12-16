//type:fn
//options_all:--cppcli
// new (not gcnew) of cli array type, error recovery.
void f() {
 array<int> ^a = new array<int>{1,2};
}
