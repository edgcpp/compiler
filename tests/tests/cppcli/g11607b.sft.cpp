//remark:C++/CLI trivial properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

	ref struct B {
	  virtual property int p;
	};
	
	ref struct D: B {
	  virtual property int p {
	    void set(int) override;
	  }                                                                             
	};
