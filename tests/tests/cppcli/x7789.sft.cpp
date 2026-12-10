//type:fp
//options_all:--cppcli
// EDGcpfe/12272
// Reduced from Microsoft transitions_doublethunking_DTarray_001.C:
typedef int (__clrcall *FPC)(int);
struct A;
typedef int (__clrcall A::*MPC)(int);

int f1(int i) { return i+23; }
struct A {
        A();
        int f2(int i) { return i-10; }
        static int f3(int i) { return i-3; }

        static FPC fpc1b[2];
        static const FPC fpc1d[2];

        static MPC mpc1b[2];
        static const MPC mpc1d[2];
}a;

FPC A::fpc1b[2] = { &f1,&A::f3 };
const FPC A::fpc1d[2] = { &f1,&A::f3 };

MPC A::mpc1b[2] = { &A::f2,&A::f2 };
const MPC A::mpc1d[2] = { &A::f2,&A::f2 };
