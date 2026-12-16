//remark:C++/CLI events
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be



delegate int D();
template<class T> ref class C {
  event T ping;
};

template ref class C<D^>;

