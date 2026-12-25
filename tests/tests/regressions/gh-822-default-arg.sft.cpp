//type:rp
//options:--microsoft_version 1300:--g++ --gnu_version=30300:--diag_warning=nonstd_default_arg
// Some modes accept default arguments in a function typedef.  Make sure those
// are not lost for static member functions of class templates, and that the
// qualifiers of the parameters of one function do not affect another.
typedef int F(int = 1);
template<class T> struct A { static F f; static F g; };
template<class T> int A<T>::f(int x) { x += 1; return x; }
template<class T> int A<T>::g(const int x) { return x; }
template struct A<char>;

// These default arguments are scanned at the end of the class.
template<class T> struct B {
  typedef int G(T = T(3));
  static G f;
};
template<class T> int B<T>::f(T x) { x += 1; return x; }
struct C {
  typedef int H(int = 5);
  template<class T> struct N { static H f; };
};
template<class T> int C::N<T>::f(int x) { x += 1; return x; }

int main() {
  if (A<int>::f() != 2 || A<int>::g() != 1) return 1;
  if (B<int>::f() != 4) return 2;
  if (C::N<int>::f() != 6) return 3;
  return 0;
}
