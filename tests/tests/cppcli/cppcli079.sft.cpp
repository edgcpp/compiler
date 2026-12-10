/* Created on 07/22/11. */
/* GNATS entry EDGcpfe/11916. */
//type:fp
//options_all:--cppcli 
generic<class T> public interface struct I
{
};

generic<class T> public ref struct G1 : I<T>
{
};
generic<class T> public ref struct G2 : I<int>
{
};

public ref class R
{
public private:
       generic<class T> int foo(I<T>^ t) {
               if(T::typeid == int::typeid)
                       return 10;
               else if(T::typeid == char::typeid)
                       return 100;
               else
                       return 1;
       }
};

int main()
{
               R^ r = gcnew R;
               int n = 0;

               G1<char>^ g1 = gcnew G1<char>;
               G2<char>^ g2 = gcnew G2<char>;

               n += r->foo(g1);
               n += r->foo(g2);

               return !(n == 110);
}
