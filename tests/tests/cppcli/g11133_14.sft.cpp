//remark:C++/CLI delegate types
//options:--cppcli;fp:--cppcli --parse;fp
//eccp_command:eccp_cp_gen_be

template<class T> ref class RCT {
  delegate int D1(int);
  delegate T* D2(T);
  delegate T D3;
};
template ref class RCT<double()>;

