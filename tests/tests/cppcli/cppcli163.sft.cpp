/* Created on 12/16/11. */
/* GNATS entry EDGcpfe/12526. */
//options_all:--cppcli
//type:fp
public ref struct C{};

public ref struct D : C
{
        typedef int B;
        int f(::C ^hb)
        {
                return hb->GetType() == B::typeid? 0 : 1;
        }
};

int main()
{
	D^ d = gcnew D();
	C^ b = gcnew C();
	return d->f(b);
}
