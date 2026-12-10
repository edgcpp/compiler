//remark:C++/CLI handles to nonreal class types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct R {};
template <class S,template<class> class T> void foo(R^ r, T<S>^ t) { }
