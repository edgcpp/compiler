//remark:C++/CLI named overrides on static constructors
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

ref class a_base_object {
public:
  virtual void foo();
};
 
ref class a_derived_object : public a_base_object {
public:
  static a_derived_object() = a_base_object::foo;
};
