//type:fn
//options:--c++20
//remark:Deduction guides differing only in their return types are diagnosed

template<class T> struct A { A(); A(T); };
A() -> A<int>;
A() -> A<float>;  // error: redeclaration

// The return type of a deduction guide template is part of its signature,
// so these are distinct guides.
template<class T> A(T) -> A<T>;
template<class T> A(T*) -> A<T>;
template<class T> A(T*) -> A<T*>;

template<class T> struct B { B(T); };
B(int) -> B<int>;
B(int) -> B<long>;  // error: redeclaration
B(long) -> B<long>;
