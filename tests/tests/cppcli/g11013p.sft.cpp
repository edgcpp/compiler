//remark:C++/CLI scoped enum types
//type:fp
//name:
//options:
//options_all:--cppcli  --microsoft_version=1600
//cases:
//source_files:
//input_files:
//output_files:
//ulimit:
//linker_options:
//execution_args:
//script:

  enum E: unsigned long long {
    x = 0xFFFFFFFF,
    y = x+1
  };
  static_assert(y == 0x100000000, "Error");
