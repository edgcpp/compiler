//remark:C++/CLI properties/events in interface class types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct S {
  property int P {
    int get();
  }
};

