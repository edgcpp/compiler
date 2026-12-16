//remark:C++/CLI attributes on generics and templates
//options:--cppcli --parse;fp:--cppcli;fp
//eccp_command:eccp_cp_gen_be

template<class T> [Any(2)] void f(T) {}

