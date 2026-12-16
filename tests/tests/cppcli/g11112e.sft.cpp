//remark:C++/CLI properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  property int p {
    int get();
  }
  property int p[int] {
    void set(int, int);
    int get(int);
  }
  property int q {
    int get();
  }
};

