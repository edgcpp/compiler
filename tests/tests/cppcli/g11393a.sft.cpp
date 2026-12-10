//remark:C++/CLI static constructor declarations in standard class types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

class an_object {
public:
  static (an_object)();
};

struct X {
  (X());
};

