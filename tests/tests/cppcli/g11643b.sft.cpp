//remark:C++0x explicit conversion operators
//options:--cppcli;fn:--c++0x;fp
//eccp_command:eccp_cp_gen_be

struct S {
  explicit operator bool();
};
