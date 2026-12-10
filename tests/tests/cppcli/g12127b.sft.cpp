//remark:C++/CLI "static initonly" instead of "initonly static"
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
public enum struct ClassID { x = 0 };
public ref struct GR {
 static initonly ClassID id = ClassID::x;
 static initonly int i = 0;
};
