//remark:C++/CLI named overrides in standard classes
//options:--cppcli;fn
//eccp_command:eccp_cp_gen_be

/* Classes that are not ref classes cannot specify named overrides. */
 
class a_native_base_class {
public:
  virtual void base_method() {
  }  /* a_native_base_class::base_method */
};  /* class a_native_base_class */
 
class a_native_derived_class : public a_native_base_class {
public:
  virtual void method() = a_native_base_class::base_method {
  }  /* a_native_derived_class::method */
};  /* class a_native_derived_class */
