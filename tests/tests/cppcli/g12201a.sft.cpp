//remark:C++/CLI trivial events in interfaces
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

delegate int somedel();
public  interface struct IABC {
       event somedel^ E;
};
public  ref struct ABC : IABC {
       virtual event somedel^ E;
};
