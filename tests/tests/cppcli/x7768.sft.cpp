//type:fp
//options_all:--cppcli
// Check access on constructor use
// Allow parameter array on first argument for use as default constructor.
// EDGcpfe/12173
using namespace System;

ref class R{
        R(){ ctorCalled = 20; }
public:
        R(... array<Object^>^ arr){ ctorCalled = 19; }
        static int ctorCalled;
};

int main()
{
        R::ctorCalled = 0;
        R^ r = gcnew R;

        return r->ctorCalled-19;
}
