//remark:C++/CLI inheriting constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref struct B abstract {
  generic<typename T, typename U>
  virtual T F(T t, U u) abstract;
  generic<typename T> where T : System::IComparable
  virtual T G(T t) abstract;
};
ref struct D : B {
  generic<typename X, typename Y>  
  virtual X F(X x, Y y) override; // Okay  generic<typename T> virtual T 
  generic<typename T>
  virtual T G(T t) override;
      // error, constraint mismatch
};

