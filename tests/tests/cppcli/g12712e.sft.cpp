//remark:C++/CLI interface classes and data members
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

interface class InterfaceClass
{
                int g; // There should be an error here.
};
