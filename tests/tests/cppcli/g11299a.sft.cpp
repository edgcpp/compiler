//remark:C++/CLI metadata reading
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct S {
  event System::Action ^exec {
    void add(System::Action^);
    void remove(System::Action^);
  }
};

