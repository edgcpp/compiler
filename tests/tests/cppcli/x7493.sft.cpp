//type:fp
//options_all:--cppcli
// Static conversion functions
template <class T, class U> ref struct A {                 
static operator U^(A<T, U>^);                                   
};

void f(A<int, int> ^ha) {
 int ^hi = ha;
}
