template<typename T, typename U> constexpr bool same = false;
template<typename T> constexpr bool same<T, T> = true;

template<typename T> struct C { template<typename U> C(U); };
template<typename T> C(T *) -> C<T>;
C(int) -> C<char>;

template<typename T> struct B : C<T> { using C<T>::C; };
template<typename T> using A = C<T>;
