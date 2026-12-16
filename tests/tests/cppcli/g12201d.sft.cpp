//remark:C++/CLI overriding and trivial properties
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

public delegate void Delegate();

public interface class Interface1
{
public:
  event Delegate^ Event;
};

public ref class Class1 : Interface1 {
public:
  virtual event Delegate^ Event;
};
