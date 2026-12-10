//remark:C++/CLI overriding and trivial properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

delegate void D();
	ref struct B {
	  virtual event D ^E {
	    void add(D^) = 0;
	    void remove(D^) = 0;
	    void raise() = 0;
	  }
	};
	
	ref struct R: B {
	  virtual event D^ E;
	}
