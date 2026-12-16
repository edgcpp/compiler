//remark:C++/CLI handles and references
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

typedef int %TRI;
typedef TRI %TRI2;
typedef TRI &RTRI; // (1)

typedef int &RI;
typedef RI &RI2;   // Okay.
typedef RI %TRRI;  // (2)
