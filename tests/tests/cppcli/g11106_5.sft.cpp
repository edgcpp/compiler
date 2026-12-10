//remark:C++/CLI literal/initonly fields
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

class C {
  literal int N = 20;
  initonly static int S = 20;
};

