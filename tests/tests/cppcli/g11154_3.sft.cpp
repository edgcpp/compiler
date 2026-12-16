//remark:C++/CLI managed/non-managed class restrictions
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class X {};

typedef X^ T1;
typedef X% T2;
typedef X *T3;
typedef X (*T3b);
typedef X& T4;
typedef X (&T4b);
typedef X T5[1];
typedef X^* T6;
typedef X^& T7;
typedef X%* T8;
typedef X%& T9;

