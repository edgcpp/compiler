//type:fp
//options:--c++14:--c++20
//remark:thread_local static data member templates are accepted

template<class T> thread_local int v = 0;

struct A {
  template<class T> static thread_local int w;
};
template<class T> thread_local int A::w = 1;

template<class X> struct B {
  template<class T> static thread_local int w;
  template<class T> static int get() { return w<T>; }
};
template<class X> template<class T> thread_local int B<X>::w = 2;

int f() {
  return v<int> + A::w<int> + B<int>::w<char> + B<long>::get<int>();
}
