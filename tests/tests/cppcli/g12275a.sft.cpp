//remark:C++/CLI elaborated T::typeid construct
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public ref struct B{};

public ref struct D : B
{
        int B;
        int f(::B ^hb)
        {
                return hb->GetType() == ref struct B::typeid? 0 : 1;
        }
};
