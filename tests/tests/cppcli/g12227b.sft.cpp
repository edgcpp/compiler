//remark:C++/CLI handles to nonreal class types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<class T> struct X;
template<class T> ref struct S {
  X<T> ^h;
};

template<class T>
void f(X<T> ^h);
