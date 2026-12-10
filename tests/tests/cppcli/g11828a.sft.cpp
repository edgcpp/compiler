//remark:C++/CLI overriding in generics loaded from metadata
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;
int main()
{
       Collections::Generic::List<int>^ li;
       li->Add(1);
}
