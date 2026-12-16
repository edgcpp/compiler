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

namespace N {
  enum struct E { e = sizeof(struct S*) };

  struct S *p;
}

