//remark:C++/CLI pointer-to-member types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

template<class T> void f(int T::*p);
ref class A { int x; };
int main() {
  f<A>(0);
}
