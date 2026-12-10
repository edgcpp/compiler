//remark:C++/CLI:Invalid template-dependent delegate types
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

class foo {};
 
template <class T> ref class bar {
  delegate T D;
};
 
template ref class bar<foo>;
