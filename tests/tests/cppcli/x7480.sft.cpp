//type:fp
//options_all:--cppcli
// EDGcpfe/11754
ref class X
{
public:
                int m1;
};
 
ref class M: public X
{
                int func() { return m1; }
};
