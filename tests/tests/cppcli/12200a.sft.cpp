//remark:Nested classes in __interface classes
//options:--microsoft;fp:--cppcli;fp


  __interface IFoo
{
    class Bar1
    {
    };

    struct Bar2
    {
    };

    union Bar3
    {
        int x;
        float y;
    };
};

int main()
{
        IFoo* p1;
        IFoo::Bar1* p2;
        IFoo::Bar2* p3;
        IFoo::Bar3* p4;
        return 0;
}
