//remark:C++/CLI __clrcall convention and ellipsis parameters
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

	generic<typename  T> void f(T) {
	  typedef void F(T, ...);  // Error since F is implicitly __clrcall?
	  // ...
	}
