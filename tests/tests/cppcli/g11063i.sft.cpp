//remark:C++/CLI handles and references
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

typedef int ^HI;
typedef HI AHI[10];

typedef void ^HV;

typedef void (%TRF)();
typedef int (%TRA)[5];
typedef int (HA)[5];

