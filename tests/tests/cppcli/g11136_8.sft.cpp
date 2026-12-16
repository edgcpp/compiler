//remark:C++/CLI static constructors
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface class IC {
  static IC();
};
static IC::IC() {}

ref class RC {
  static RC();
};
static RC::RC() {}

