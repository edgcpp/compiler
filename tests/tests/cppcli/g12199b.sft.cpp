//remark:C++/CLI definitions of static member functions of interface classes
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

interface struct IFoo {
  static property int Size {
    int get();
    void set(int);
  }
};
int IFoo::Size::get() { return 10;}
void IFoo::Size::set(int i) {}
