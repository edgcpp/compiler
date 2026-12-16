//type:fp
//options_all:--cppcli --c++11_sfinae
// Delegate gcnew
delegate void D(int, float);
ref class A {
public:
void f(int);
void f(int, float);
A(const A%);
};
template <class T> auto f(T p) -> decltype(gcnew D(%p, &T::f)) {
 return nullptr; 
}
int main() {
 A ^h = nullptr;
 f(*h);
}
