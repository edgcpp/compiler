//remark:C++/CLI elaborated T::typeid construct
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

  ref struct RS {};
  System::Type^ g() {
    return ref struct RS::typeid;  // Now accepted in C++/CLI mode.
  }
