//remark:C++/CLI events
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


delegate int D();
ref class C {
  event D^ ping {
    void add(D handler);
    int remove(D ^handler);
    int raise(int);
  }
};

