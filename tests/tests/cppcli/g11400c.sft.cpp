//remark:C++/CLI managled class member constraints
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface struct I {
  property int p {
    int get();
  }
};

int I::p::get() { return 1; }
