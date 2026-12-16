//remark:C++/CLI extended access specifiers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class B {
public private:
  void internal();
private public:
  void internal2();
public public:
  void pub();
};

