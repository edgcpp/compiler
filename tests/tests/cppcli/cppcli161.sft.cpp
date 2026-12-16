/* Created on 12/16/11. */
/* GNATS entry EDGcpfe/12526. */
//options_all:--cppcli
//type:fp
public ref struct B{};

public ref struct D : B
{
        int B;
        int f(::B ^hb)
        {
                return hb->GetType() == B::typeid? 0 : 1;
        }
};
