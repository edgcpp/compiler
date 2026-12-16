//Remark:C++/CLI property/event syntax (alternative)
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref  class GC_BaseClass {
public:
       property __inline int Size {
                            int get(){return 0;}
                            void set(int value){}
         }
};
