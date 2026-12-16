//remark:C++/CLI properties
//options:--cppcli;fp:--cppcli -DNEG;fn
//eccp_command:eccp_cp_gen_be

ref struct S1 {
  property int p[int] { int get(int); }
  property int p;
  static property int p[unsigned] { int get(unsigned); }
  property int p[char, int] { int get(char, int); }
};

#ifdef NEG
ref struct S2 {
  property int p;
  property int p[int] { int get(int); }
  property int p;
};


ref struct S3 {
  property int p[int] { int get(int); }
  property int p;
  property int p[int] { int get(int); }
};
#endif


ref struct S4 {
  int get();
  property int p[int] { int get(int); }
};

