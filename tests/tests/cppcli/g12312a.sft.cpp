//remark:C++/CLI cli::array constraints
//options:--cppcli -DNEG;fn:--cppcli;fp
//eccp_command:eccp_cp_gen_be

int main()
{
                array<int, 32>^ arr3 = gcnew array<int, 32>(1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1); // OK
#ifdef NEG
                array<int, 33>^ arr4 = gcnew array<int, 33>(1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1); // Should emit error
#endif
}
