//remark:C++/CLI 
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

static_assert(!__is_class(System::Int32),
              "System::Int32 specifier should be treated like int");

