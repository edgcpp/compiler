//remark:C++/CLI overriding in interfaces
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct RI {};
interface struct RJ: RI {};

interface struct I {
 RI^ f();
};
interface struct J: I {
 RJ^ f();
};


