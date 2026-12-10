//remark:C++/CLI derivation structure of delegates
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

using namespace System;

public delegate void D();

public value class Results abstract sealed
{
public:
// Result variables
        static short int BasePset = 0;
        static short int BasePget = 0;

        static short int DerivedPset = 0;
        static short int DerivedPget = 0;

        static short int BaseEraise = 0;
        static short int BaseEadd = 0;
        static short int BaseEremove = 0;

        static short int DerivedEraise = 0;
        static short int DerivedEadd = 0;
        static short int DerivedEremove = 0;
};

public ref class Base
{
public:
        virtual property int P
        {
                void set(int item)
                {
                        // Signal set in base class ran
                        ++Results::BasePset;
                        Console::WriteLine("virtual void Base::P::set(int item={0})", item);
                        data = item;
                }

                int get()
                {
                        // Signal get in base class ran
                        ++Results::BasePset;
                        Console::WriteLine("virtual int Base::P::get()");
                        return data;
                }
        }

        virtual event D^ E
        {
                void raise()
                {
                        // Signal raise in base class ran
                        ++Results::BaseEraise;
                        Console::WriteLine("virtual void Base::E::raise()");
                }

                void add(D^ d)
                {
                        // Signal add in base class ran
                        ++Results::BaseEadd;
                        Console::WriteLine("virtual void Base::E::add(D^ d={0})", d? d->ToString() : "nullptr");
                }

                void remove(D^ d)
                {
                        // Signal remove in base class ran
                        ++Results::BaseEremove;
                        Console::WriteLine("virtual void Base::E::remove(D^ d={0})", d? d->ToString() : "nullptr");
                }
        }
private:
        int data;
};

