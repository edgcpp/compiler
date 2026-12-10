//remark:C++/CLI static member operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public ref struct IV {
  static IV^ operator+(IV^ iv, int i);
  static IV^ operator+(int i, IV^ iv);
  static IV^ operator+(IV ^iv1, IV ^iv2);
  static IV^ operator-(IV^ iv);
  static IV^ operator++(IV^ iv);
};
