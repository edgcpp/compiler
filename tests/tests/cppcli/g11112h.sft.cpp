//remark:C++/CLI properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

union U {
  property int p {
    int get();
  }
  double d;
};

