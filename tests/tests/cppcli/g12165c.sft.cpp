//remark:MS attributes and linkage specifications
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

  [Any(1)] extern "C" void f(); // Now valid in Microsoft mode (if "Any"
                                // is an acceptable attribute).

