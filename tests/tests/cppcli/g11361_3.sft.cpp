//remark:C++/CLI scoped enum operators
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

enum struct E: System::UInt64 { e, f };
bool i1 = E::e == E::f;
bool i2 = E::e != E::f;
bool i3 = E::e < E::f;
bool i4 = E::e > E::f;
bool i5 = E::e <= E::f;
bool i6 = E::e >= E::f;
