//remark:C++/CLI delegate types
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

#ifndef NEG
namespace delegate {
  typedef int I;
}
#endif
typedef void *I;
delegate::I f();
int x = f();

