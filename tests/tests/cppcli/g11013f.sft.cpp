//remark:C++/CLI scoped enums
//type:fp
//name:
//options:--cppcli
//options_all:
//cases:
//source_files:
//input_files:
//output_files:
//ulimit:
//linker_options:
//execution_args:
//script:
//eccp_command:eccp_cp_gen_be

enum class SE: long { s1, s2 = 3-s1 };

enum UE: unsigned long { u1, u2 = 3-u1 };

int main() {
	SE s = SE::s1;
	UE u = u1;
	UE v = UE::u2;
	//SE w = s2;
}

