//remark:C++/CLI properties
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

ref struct S1 {
  property int default[int, int] {
    int get(int, int);
  }
};

#ifdef NEG

ref struct S2 {
  property int default {
    int get();
  }
};
 
ref struct S3 {
  property int default[int, int];
};

#endif

