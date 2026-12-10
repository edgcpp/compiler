//remark:C++/CLI static accessors in nonstatic properties/events
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref class r
{
public:
    property int item
    {
        static int get ()
        {
            return 0;
        }
    }
};
 
int main (int, char**)
{
    int nret = r::item;
}
