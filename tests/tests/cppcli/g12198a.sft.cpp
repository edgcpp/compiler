//remark:C++/CLI properties and cv-qualified parameters
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;


interface struct IFoo
{
       property const int Size
       {
               const int get();
               void set(const int);
       }
       property volatile int Type
       {
               volatile int get();
               void set(volatile int);
       }
       property volatile const int AnotherType
       {
               volatile const int get();
               void set(const volatile int);
       }
       property const String^ Name
       {
               const String^ get();
               void set(const String^);
       }
       property volatile String^ Text
       {
               volatile String^ get();
               void set(volatile String^);
       }
       property const volatile String^ MoreText
       {
               volatile const String^ get();
               void set(volatile const String^);
       }
};

int main()
{
    IFoo ^f;
    return 0;
}

