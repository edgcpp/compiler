//type:fp
//options_all:--cppcli
// EDGcpfe/12235
// Reduced from Microsoft eventing_basic_event.012_001.C
// Operator synthesis
using namespace System;

public delegate void Del();
public delegate void Del1(int);

public interface class IEvent
{
        event Del1^ Event1
        {
                void add(Del1^);
                void remove(Del1^);
                void raise(int);
        }
};

public  ref class ES: public IEvent
{ 
public:
        Del1^ _d;
        event Del1^ Event1
        {
                virtual void add(Del1^){}
                virtual void remove(Del1^){}
                virtual void raise(int){}
        }
};

public ref class DES: public ES
{ 
public:
        event Del1^ Event1
        {
                virtual void add(Del1^) override;
                virtual void remove(Del1^) override;
                virtual void raise(int) override;
        }

};

void DES::Event1::remove(Del1^ d)
{
        this->_d -= d;
}
