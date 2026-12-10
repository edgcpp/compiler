//Remark:C++/CLI property/event syntax (alternative)
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref  class GC_BaseClass {
public:
       property static int Size {
                            virtual int get(){return 0;}
                            virtual void set(int value){}
         }
};
