//remark:C++/CLI and unnamed enum types
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

typedef enum
        {
        One = 1,
        Two 
        } DIGITS;

int main()
{
        DIGITS d = Two;        int i = d + (int)One;
  
        return i-3; //if this runs, it is an error.
}

