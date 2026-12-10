//remark:C++/CLI overriding and trivial properties
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

public delegate void Delegate();

public ref class Class1
{
public:
  virtual event Delegate^ Event;
};

public ref class Class2 : Class1
{
public:
  virtual event Delegate^ Event override; // C3797
};

public ref class Class3 : Class1 {
public:
  virtual event Delegate^ Event {
     void add(Delegate^ d) override {}
     void remove(Delegate^ d) override {}
  }
};
