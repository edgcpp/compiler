//remark:Microsoft mode name-qualifiers being ignored
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

  class C;
  struct S {
    operator S::C*();  // Now accepted in Microsoft bugs mode even though
  };                   // there is no S::C ("S::C" is treated as just "C").
