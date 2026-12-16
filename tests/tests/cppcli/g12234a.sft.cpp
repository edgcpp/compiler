//remark:C++/CLI qualifying names with names of fundamental types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
typedef Byte mytype;
public enum class EType1 : Byte {
  maxi = mytype::MaxValue,    // EDG: error
  maxj = Byte::MaxValue       // EDG: okay
};
