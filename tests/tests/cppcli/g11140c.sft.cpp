//remark:C++/CLI explicit conversion functions
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

	ref struct B { operator bool(); };
	ref struct D: B { explicit operator bool(); };

