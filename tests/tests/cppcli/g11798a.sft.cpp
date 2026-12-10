//remark:Rendering of assembly visibility specifier on nested class type
//options:--cppcli --no_remove;fp
//eccp_command:eccp_cp_gen_be

ref class a {
               ref class b {
               };
};

