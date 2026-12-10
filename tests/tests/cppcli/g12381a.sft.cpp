//remark:Access checking on enum base specifiers in Microsoft modes
//options:--microsoft;fp:--cppcli;fp:--c++0x;fn
//options_all:--set_flag=disable_access_checking_in_microsoft_enum_bases
//eccp_command:eccp_cp_gen_be

class P {
        private:
         typedef int T;
        };
        
        enum E: P::T { e, g };
