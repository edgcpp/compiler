//remark:C++/CLI events
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be


delegate int D();
ref class C {
  int add_ping;
  event D^ ping {
    void add(D ^handler);
    void remove(D ^handler);
    int raise();
  }
};

