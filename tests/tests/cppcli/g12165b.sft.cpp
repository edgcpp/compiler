//remark:MS attributes and linkage specifications
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
using namespace System::Runtime::InteropServices;
[DllImportAttribute("msvcrt",CallingConvention=CallingConvention::Cdecl)]
extern "C" extern "C" void * malloc( int size );

