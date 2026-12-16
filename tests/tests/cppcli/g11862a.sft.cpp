//remark:C++/CLI initializers for generic types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

generic <class T>
where T : value class
void f(T t) {
 T t2 = { t };
}
