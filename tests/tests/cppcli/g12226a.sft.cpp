//remark:C++/CLI pin_ptr/interior_ptr constraints
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
int main() {
 Single n;
 pin_ptr<Single> ppn = &n;
 interior_ptr<Single> ipn;
}
