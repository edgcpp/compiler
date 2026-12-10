//remark:C++/CLI handles and references
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

int i;

typedef int ^HI;
#ifdef NEG
int ^hi;
HI hi2;
#endif

void f1(int ^hi) {}

typedef int %TRI;

void f2(int %tri) {}

