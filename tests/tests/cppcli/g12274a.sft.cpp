//remark:C++/CLI static data member initializers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public ref struct R {
  static const int ndim = 2;
  array<int, ndim>^ arr1;
};
