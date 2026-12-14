//type:fp
//options:--c++23
//remark:Inherited deduction guides are not redeclarations of user guides
// A deduction guide generated from an inheriting constructor (here, from the
// guide B(int) -> B<char>) can have the same parameters as a user-declared
// guide of the derived class template.  That is not a redeclaration:
// overload resolution prefers the guide that is not inherited.

template<typename T> struct B { B(T); };
B(int) -> B<char>;
template<typename T> struct D : B<T> { using B<T>::B; };
D(int) -> D<long>;
void check(D<long>);
using X = decltype(check(D(0)));

template<typename T> struct D2 : B<T> { using B<T>::B; };
D2(int) -> D2<char>;
void check(D2<char>);
using Y = decltype(check(D2(0)));

// A user-declared guide that follows a use of the inherited guides.
template<typename T> struct D3 : B<T> { using B<T>::B; };
void check_char(D3<char>);
using Z1 = decltype(check_char(D3(0)));
D3(int) -> D3<long>;
void check_long(D3<long>);
using Z2 = decltype(check_long(D3(0)));
