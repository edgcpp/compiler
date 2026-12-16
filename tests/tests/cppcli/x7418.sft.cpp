//type:fn
//options_all:--cppcli
ref class A {
 public:
 A();
 A(int);
 A(const A%);
};
template <class T> auto f5(T p) -> decltype(gcnew T[5]);
int main() {
A a;
f5(a);
}
