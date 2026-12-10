//remark:C++/CLI attributes on generics and templates
//options:--cppcli --parse;fp:--cppcli;fp
//eccp_command:eccp_cp_gen_be

generic<class T> [Any(2)] delegate void F(T);

void g(F<int> ^h) {
  h(2);
}
