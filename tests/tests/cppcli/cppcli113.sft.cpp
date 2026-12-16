/* Created on 08/18/11. */
/* GNATS entry EDGcpfe/11979. */
//options_all:--cppcli
//type:fn
#using <mscorlib.dll>
using namespace System;


typedef pin_ptr<int> PINNY;

ref class R{
        private:
                pin_ptr<int> pi;
        public:
                pin_ptr<int> pi2;
                PINNY pi3;
};

value class V{
        private:
                pin_ptr<int> pi;
        public:
                pin_ptr<int> pi2;
};

class N{
        private:
                pin_ptr<int> pi;
        public:
                pin_ptr<int> pi2;
};

int main()
{
        R^ r = new R;
        V v;
        N n;

        union { int a; pin_ptr<int> pa; };

        return 1; //if this runs, it is an error.
}
