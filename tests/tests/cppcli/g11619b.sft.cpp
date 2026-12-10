//Remark:C++/CLI property/event syntax (alternative)
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

ref  class GC_BaseClass {
public:
       virtual property virtual int Size {
                            virtual int get(){return 0;}
                            virtual void set(int value){}
         }
};
