//remark:C++/CLI operator function declarations
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class A {
  static bool operator==(A^% a1, A^% a2);
};

