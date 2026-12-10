//remark:C++/CLI delayed scanning of in-class initializer
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

generic<class T, class U> public value struct V
{
        static int i = 0 x;
        static operator interior_ptr<V>(V% v) { ++i; return &v; }
};

int main()
{
        V<int,char>^ v = V<int,char>();
        interior_ptr<V<int,char> > pv = *v;

        return !(V<int,char>::i == 1);
}

