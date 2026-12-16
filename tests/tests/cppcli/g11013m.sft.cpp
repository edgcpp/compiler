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

  enum class Primary { red, green, blue };
  enum class Danger { green, yellow, red };  // No conflict on "red".
  enum Code: unsigned char { yes, no, maybe };
  void f() {
    Primary p = Primary::red;  // Enum-qualifier is required to access
                               // scoped enumerator constants.
    Code c = Code::maybe;  // Enum qualifier is allowed (but not required)
  }                        // for unscoped enumeration types.
