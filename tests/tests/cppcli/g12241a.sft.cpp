//remark:C++/CLI in-class initializers
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public value class V {};
public ref class R {
 static V v1 = V();   // EDG: okay
 static V v2 = value class V();   // EDG: error
};
