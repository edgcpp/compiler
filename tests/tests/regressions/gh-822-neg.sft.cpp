//type:fn
//options:--c++11 -tused:--c++20 -tused:--c++20 --g++ --gnu_version=150000 -tused:--c++20 --clang_version 210100 -tused:--ms_c++20 --microsoft_version 1950 -tused
// Parameters that are const in the definition of a member function of a class
// template, or because of the template argument.
template<class T> struct B {
  void only_in_definition(int, T);
  void in_both(const int, const T);
  void in_class(const T a) { a += 1; }  // Error.
  void from_argument(T);
  struct N { void f(int); };
};
template<class T> void B<T>::only_in_definition(const int a, const T b) {
  a += 1;  // Error.
  b += 1;  // Error.
}
template<class T> void B<T>::in_both(const int a, const T b) {
  a += 1;  // Error.
  b += 1;  // Error.
}
template<class T> void B<T>::from_argument(T a) {
  a += 1;  // Error for B<const int>.
}
template<class T> void B<T>::N::f(const int a) {
  a += 1;  // Error.
}
template<class ...T> struct P { void f(const T...); };
template<class ...T> void P<T...>::f(T ...a) {
  int d[] = {(a = 1)...};  // Error for the "const int" in main.
}

int main() {
  B<int> b;
  b.only_in_definition(1, 2);
  b.in_both(1, 2);
  b.in_class(1);
  b.from_argument(1);  // No error.
  B<int>::N().f(1);
  B<const int>().from_argument(1);
  P<int, const int>().f(1, 2);
}
