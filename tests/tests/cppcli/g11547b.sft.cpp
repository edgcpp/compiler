//remark:C++/CLI dispose pattern (should be negative?)
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref struct X {
  void Dispose();
};
ref struct Y {
  void Finalize();
};
ref struct Z {
  void Dispose(bool);
};

