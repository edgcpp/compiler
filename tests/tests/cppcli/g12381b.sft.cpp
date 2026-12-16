//remark:Access checking on enum base specifiers in Microsoft modes
//options:--microsoft;fp:--cppcli;fp:--c++0x;fn
//options_all:--set_flag=disable_access_checking_in_microsoft_enum_bases
//eccp_command:eccp_cp_gen_be

           struct S { private: typedef int I; };
           enum E: S::I { e };
