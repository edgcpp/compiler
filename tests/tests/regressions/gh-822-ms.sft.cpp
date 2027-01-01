//type:rp
//options:--microsoft_version 1400:--microsoft_version 1500
// Early Microsoft compilers take the top-level qualifiers of parameters into
// account to match virtual functions.  Make sure those of a declaration in a
// class template are not dropped too early.
template<class T> struct B { virtual int f(const int); };
template<class T> int B<T>::f(const int) { return 1; }
struct D : B<int> { int f(const int) { return 2; } };

int main() {
  D d;
  B<int> *p = &d;
  return p->f(1) != 2;
}
