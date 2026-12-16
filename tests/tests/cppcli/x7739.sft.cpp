//type:fp
//options_all:--cppcli
// EDGcpfe/12265
// const under handle in template deduction
template <class T>
value struct Alloc {};
ref struct R{};
template<class T> size_t foo(const T^ Src, Alloc<T^>%);
template<class T> size_t foo(const T^ Src, Alloc<const T^>%);
int main(void) {
  Alloc< const R^> al;
  R ^y = nullptr;
  foo(y, al);
}
