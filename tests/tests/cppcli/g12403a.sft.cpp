//remark:C++/CLI error recovery on context-sensitive keywords
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class foo
{
public:
   foo();
private:
 
   property asdf badprop
   {
      asdf get();
      void set(asdf val);
   }
   property bool bar
   {
      bool get();
      void set(bool val);
   }
};

foo::foo()
{
   bar = false;
}

