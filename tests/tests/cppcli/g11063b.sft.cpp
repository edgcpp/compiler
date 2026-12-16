//remark:C++/CLI handles and references
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

typedef void ^HV;
typedef void %TRV;

typedef int (^HF)() throw();
typedef int (%TRF)() throw();

typedef int (^HA)[4];
typedef int (%TRA)[4];

typedef int ^AHI[4];
typedef int %ATRI[4];

