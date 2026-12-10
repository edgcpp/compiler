/* Created on 11/18/11. */
/* GNATS entry EDGcpfe/12447. */
//type:fp
//options_all:--cppcli
delegate void Howdy();

ref class Tiger
{
public:
                event Howdy^ MyEvent;
};

ref class TigerDerived : Tiger
{
};



void Test()
{
                TigerDerived^ a;
                a->MyEvent += gcnew Howdy(Test);
                a->MyEvent::add(gcnew Howdy(Test));
}
